#pragma once

typedef struct Process {
    int argc;
    char **argv;
} Process;

typedef struct Command {
    int n;
    Process *procs;
} Command;

void command_init(Command *cmd);
void command_free(Command *cmd);
int parser_parse(const char *line, Command *cmd);
