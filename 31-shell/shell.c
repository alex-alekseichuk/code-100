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
 *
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

    Command cmd;
    command_init(&cmd);

    pid_t pids[MAX_CHILD_NUM];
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

            pids[pids_n++] = child_pid;
        }

        if (pids_n >= 2) {
            close(fds[0][0]);
            close(fds[0][1]);
        }
        if (pids_n >= 3) {
            close(fds[1][0]);
            close(fds[1][1]);
        }

        for (int i = 0; i < pids_n; ++i) {
            waitpid(pids[i], NULL, 0);
        }
    }

    command_free(&cmd);

    return status;
}
