#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#include "lexer.h"
#include "parser.h"
#include "string.h"

/**
 * Get input from stdin and parse it into the commands to run.
 * @param cmd output the parsed command
 * @return 0 for exit the shell, 1 for correct command to run
 */
int input_command(Command *cmd) {
    char *line = NULL;
    size_t len = 0;

    while (1) {
        printf("> ");
        fflush(stdout);

        ssize_t result = getline(&line, &len, stdin);
        if (result == -1) {
            if (errno == EINTR) { // ^C
                continue;
            }

            // pure EOF ^D
            if (line != NULL) free(line);
            return 0;
        }

        str_trim_in_place(line);

        // empty input
        if (strlen(line) == 0) {
            continue;
        }

        if (!strcmp(line, "exit")) {
            if (line != NULL) free(line);
            return 0;
        }

        if (!parse_line(line, cmd)) {
            printf("Incorrect command\n");
            continue;
        }

        if (line != NULL) free(line);
        return 1;
    }
}

#define MAX_CHILD_NUM 255

int main(void) {
    int status = EXIT_SUCCESS;

    if (!isatty(STDIN_FILENO)) {
        printf("Non-interactive shell usage.\n");
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

    // Wait until this shell is in the foreground
    while (tcgetpgrp(STDIN_FILENO) != getpgrp()) {
        kill(-getpgrp(), SIGTTIN);
    }

    // Become leader of our own process group
    pid_t pid = getpid();

    if (getpgrp() != pid) {
        if (setpgid(pid, pid) == -1) {
            perror("setpgid");
            exit(EXIT_FAILURE);
        }
    }

    // Take control of terminal
    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1) {
        perror("tcsetpgrp");
        exit(EXIT_FAILURE);
    }

    Command cmd;
    command_init(&cmd);

    // pid_t pids[MAX_CHILD_NUM];
    int pids_n = 0;

    while (1) {
        int result = input_command(&cmd);
        if (result == 0) {
            break;
        }
        // if (result < 0) {
        //     status = EXIT_FAILURE;
        //     break;
        // }

        if (cmd.n > MAX_CHILD_NUM) {
            printf("Too many children processes.\n");
            continue;
        }

        int fds[2][2] = {
            {-1, -1},
            {-1, -1},
        };
        int ifd = 1;
        pids_n = 0;

        pid_t pgid = 0;
        pid_t last_child = 0;

        for (int i = 0; i < cmd.n; ++i) {
            ifd = 1 - ifd;
            if (cmd.n > 0 && i < cmd.n - 1) {
                if (i >= 2) {
                    close(fds[ifd][0]);
                    close(fds[ifd][1]);
                    fds[ifd][0] = -1;
                    fds[ifd][1] = -1;
                }
                if (pipe(fds[ifd]) == -1) {
                    perror("Can't pipe.");
                    status = EXIT_FAILURE;
                    break;
                }
            }

            pid_t child_pid = fork();
            if (child_pid < 0) {
                status = EXIT_FAILURE;
                break;
            }

            if (child_pid == 0) {
                if (pgid == 0)
                    pgid = getpid();
                setpgid(0, pgid);

                // Restore default signal handling
                signal(SIGINT, SIG_DFL);
                signal(SIGQUIT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);

                if (cmd.n > 0 && i < cmd.n - 1) {
                    dup2(fds[ifd][1], STDOUT_FILENO);
                }
                if (cmd.n > 0 && i > 0) {
                    dup2(fds[1-ifd][0], STDIN_FILENO);
                }
                // Close every pipe fd inherited from the parent, including
                // the original ends of the pipes just dup2'd into 0/1.
                // Otherwise, this child keeps a write end of an upstream
                // pipe open and that pipe never reaches EOF.
                for (int j = 0; j < 2; ++j) {
                    for (int k = 0; k < 2; ++k) {
                        if (fds[j][k] != -1) {
                            close(fds[j][k]);
                            fds[j][k] = -1;
                        }
                    }
                }

                Process *p = &(cmd.procs[i]);

                if (p->stdin_filename != NULL) {
                    close(STDIN_FILENO);
                    if (-1 == open(p->stdin_filename, O_RDONLY)) {
                        printf("Can't open file %s for reading: errno=%d, error=%s\n",
                            p->stdin_filename, errno, strerror(errno));
                        exit(EXIT_FAILURE);
                    }
                }

                if (p->stdout_filename != NULL) {
                    close(STDOUT_FILENO);
                    if (-1 == open(p->stdout_filename, O_CREAT|O_WRONLY|O_TRUNC, S_IRWXU)) {
                        printf("Can't open file %s for writing: errno=%d, error=%s\n",
                            p->stdout_filename, errno, strerror(errno));
                        exit(EXIT_FAILURE);
                    }
                }

                execvpe(p->argv[0], p->argv, p->envp);
                exit(EXIT_FAILURE);
            }

            if (pgid == 0)
                pgid = child_pid;
            setpgid(child_pid, pgid);

            last_child = child_pid;

            // pids[pids_n++] = child_pid;
            pids_n++;
        }

        // Close any pipe fds still open in the shell. Covers both the
        // success path and the mid-loop failure paths (pipe/fork error);
        // fds are tracked as -1 once closed.
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                if (fds[i][j] != -1) {
                    close(fds[i][j]);
                    fds[i][j] = -1;
                }
            }
        }

        tcsetpgrp(STDIN_FILENO, pgid);

        if (pids_n > 0) {
            int wstatus = 0;
            // Reap the last child first so its exit status is available.
            while (waitpid(last_child, &wstatus, 0) == -1 && errno == EINTR) {
                // interrupted; retry
            }
            // Reap the remaining children in the group.
            for (;;) {
                pid_t wpid = waitpid(-pgid, NULL, 0);
                if (wpid == 0 || (wpid == -1 && errno != EINTR))
                    break;
            }
            // Propagate the last command's exit status (128 + signal if it
            // was killed). Only a fully spawned pipeline reports its
            // status; a spawn failure already set EXIT_FAILURE.
            if (pids_n == cmd.n) {
                if (WIFEXITED(wstatus))
                    status = WEXITSTATUS(wstatus);
                else if (WIFSIGNALED(wstatus))
                    status = 128 + WTERMSIG(wstatus);
            }
        }

        tcsetpgrp(STDIN_FILENO, getpgrp());
    }

    command_free(&cmd);

    return status;
}
