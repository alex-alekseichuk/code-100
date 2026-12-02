#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "string.h"

typedef struct Process {
    int argc;
    char **argv;
} Process;

void process_init(Process *proc) {
    proc->argc = 1;
    proc->argv = calloc(2, sizeof(char *));
    proc->argv[0] = NULL;
    proc->argv[1] = NULL;
}

void process_free(Process *proc) {
    if (proc->argv != NULL) return;
    for (int i = 0; i < proc->argc; i++) {
        free(proc->argv[i]);
    }
    free(proc->argv);
    proc->argv = NULL;
    proc->argc = 0;
}

typedef struct Command {
    int n;
    Process *procs;
} Command;

void command_init(Command *cmd) {
    cmd->n = 0;
    cmd->procs = NULL;
}

void command_free(Command *cmd) {
    if (cmd->procs == NULL) return;
    for (int i = 0; i < cmd->n; i++) {
        process_free(cmd->procs + i);
    }
    free(cmd->procs);
    cmd->n = 0;
    cmd->procs = NULL;
}

typedef enum mode_t {
    SPACE,
    REGULAR,
    IN_QUOTE,
    IN_DOUBLE_QUOTE,
} mode_t;

void next_arg(Command *cmd, char ch) {
    if (cmd->procs == NULL) {
        cmd->procs = (Process *) malloc(sizeof(Process));
        cmd->n = 1;

        process_init(cmd->procs);
    }

    cmd->procs[cmd->n] = process_init(cmd->procs[cmd->n], argc, argv);
}

int command_parse(Command *cmd, const char *line) {
    if (cmd->procs != NULL) {
        command_free(cmd);
    }

    if (line == NULL || strlen(line) == 0) return 0;

    mode_t mode = SPACE;
    for (int i = 0, n = strlen(line); i < n; ++i) {
        switch (mode) {
            case SPACE:
                if (isspace(line[i])) continue;
                switch (line[i]) {
                    case '\'':
                        mode = IN_QUOTE;
                        break;
                    default:
                        next_arg(cmd, line[i]);
                }
            break;
        }
    }

    return 1;
}

int input_command(Command *cmd) {
    char *line = NULL;
    size_t len = 0;

    while (1) {
        printf("> ");
        ssize_t result = getline(&line, &len, stdin);

        if (result == -1) {
            if (line != NULL) free(line);
            return -1;
        }

        str_trim_in_place(line);

        if (strlen(line) == 0) {
            continue;
        }

        if (!strcmp(line, "exit")) {
            if (line != NULL) free(line);
            return 0;
        }

        int parsing_result = command_parse(cmd, line);

        if (parsing_result == 0) {
            continue;
        }

        if (parsing_result == -1) {
            printf("Incorrect command\n");
            continue;
        }

        return parsing_result;
    }

}

int main() {
    int status = EXIT_SUCCESS;

    Command cmd;
    command_init(&cmd);

    while (1) {
        int result = input_command(&cmd);
        if (result == 0) {
            break;
        }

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
