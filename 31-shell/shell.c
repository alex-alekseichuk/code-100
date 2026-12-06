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

int main(void) {
    int status = EXIT_SUCCESS;

    Command cmd;
    command_init(&cmd);

    while (1) {
        int result = input_command(&cmd);
        if (result == 0) {
            break;
        }
        // if (result < 0) {
        //     status = EXIT_FAILURE;
        //     break;
        // }

        pid_t child_pid = fork();
        if (child_pid < 0) {
            status = EXIT_FAILURE;
            break;
        }

        if (child_pid == 0) {
            execvp(cmd.procs[0].argv[0], cmd.procs[0].argv);
            exit(EXIT_FAILURE);
        }

        wait(NULL);
    }

    command_free(&cmd);

    return status;
}
