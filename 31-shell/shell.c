#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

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

        if (!parser_parse(line, cmd)) {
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
        // Non-interactive shell
        return 0;
    }

    // Wait until this shell is in the foreground
    while (tcgetpgrp(STDIN_FILENO) != getpgrp()) {
        kill(-getpgrp(), SIGTTIN);
    }

    // Become leader of our own process group
    pid_t pid = getpid();

    if (setpgid(pid, pid) == -1) {
        perror("setpgid");
        exit(EXIT_FAILURE);
    }

    // Take control of terminal
    if (tcsetpgrp(STDIN_FILENO, getpgrp()) == -1) {
        perror("tcsetpgrp");
        exit(EXIT_FAILURE);
    }

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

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

        int fds[2][2];
        int ifd = 1;
        pids_n = 0;

        pid_t pgid = 0;

        for (int i = 0; i < cmd.n; ++i) {
            ifd = 1 - ifd;
            if (cmd.n > 0 && i < cmd.n - 1) {
                if (i >= 2) {
                    close(fds[ifd][0]);
                    close(fds[ifd][1]);
                }
                if (pipe(fds[ifd]) == -1) {
                    perror("Can't pipe.");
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
                    close(fds[ifd][0]);
                    dup2(fds[ifd][1], STDOUT_FILENO);
                    close(fds[ifd][1]);
                }
                if (cmd.n > 0 && i > 0) {
                    close(fds[1-ifd][1]);
                    dup2(fds[1-ifd][0], STDIN_FILENO);
                    close(fds[1-ifd][0]);
                }
                execvp(cmd.procs[i].argv[0], cmd.procs[i].argv);
                exit(EXIT_FAILURE);
            }

            if (pgid == 0)
                pgid = child_pid;
            setpgid(child_pid, pgid);

            // pids[pids_n++] = child_pid;
            pids_n++;
        }

        if (pids_n >= 2) {
            close(fds[0][0]);
            close(fds[0][1]);
        }
        if (pids_n >= 3) {
            close(fds[1][0]);
            close(fds[1][1]);
        }

        tcsetpgrp(STDIN_FILENO, pgid);

        for (int i = 0; i < pids_n; ++i) {
            waitpid(-pgid, NULL, WUNTRACED);
        }

        tcsetpgrp(STDIN_FILENO, getpgrp());
    }

    command_free(&cmd);

    return status;
}
