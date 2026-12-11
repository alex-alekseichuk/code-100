#pragma once

typedef struct Process {
    int argc;
    char **argv;
    int envc;
    char **envp;
} Process;

typedef struct Command {
    int n;
    Process *procs;
} Command;

void command_init(Command *cmd);
void command_free(Command *cmd);
int parse_line(const char *line, Command *cmd);
