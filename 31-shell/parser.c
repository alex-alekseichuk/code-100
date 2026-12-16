#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"

#include <stdio.h>

#define LAST_PROC_ADDR(cmd) (&(cmd->procs[cmd->n-1]))

int process_init(Process *proc) {
    proc->argc = 0;
    proc->argv = calloc(1, sizeof(char *));
    if (proc->argv == NULL) return 0;
    proc->argv[0] = NULL;

    proc->envc = 0;
    proc->envp = calloc(1, sizeof(char *));
    if (proc->envp == NULL) return 0;
    proc->envp[0] = NULL;

    proc->stdin_filename = NULL;
    proc->stdout_filename = NULL;

    return 1;
}

int process_stdin(Process *proc, const char *arg) {
    proc->stdin_filename = malloc(strlen(arg) + 1);
    if (proc->stdin_filename == NULL) {
        return 0;
    }
    strcpy(proc->stdin_filename, arg);
    return 1;
}

int process_stdout(Process *proc, const char *arg) {
    proc->stdout_filename = malloc(strlen(arg) + 1);
    if (proc->stdout_filename == NULL) {
        return 0;
    }
    strcpy(proc->stdout_filename, arg);
    return 1;
}

int process_add_arg(Process *proc, const char *arg) {
    char **new_argv = realloc(proc->argv, (size_t)(proc->argc + 2) * sizeof(char *));
    if (new_argv == NULL) {
        return 0;
    }
    proc->argv = new_argv;
    proc->argv[proc->argc] = malloc(strlen(arg) + 1);
    strcpy(proc->argv[proc->argc], arg);
    proc->argc++;
    proc->argv[proc->argc] = NULL;
    return 1;
}

int process_add_var(Process *proc, const char *var_name, const char *var_value) {
    char **new_envp = realloc(proc->envp, (size_t)(proc->envc + 2) * sizeof(char *));
    if (new_envp == NULL) {
        return 0;
    }
    proc->envp = new_envp;

    // TODO: string builder
    proc->envp[proc->envc] = malloc(strlen(var_name) + strlen(var_value) + 2);
    strcpy(proc->envp[proc->envc], var_name);
    strcat(proc->envp[proc->envc], "=");
    strcat(proc->envp[proc->envc], var_value);

    proc->envc++;
    proc->envp[proc->envc] = NULL;
    return 1;
}

void process_free(Process *proc) {
    if (proc->argv != NULL) {
        for (int i = 0; i < proc->argc; i++) {
            free(proc->argv[i]);
        }
        free(proc->argv);
        proc->argv = NULL;
    }
    proc->argc = 0;

    if (proc->envp != NULL) {
        for (int i = 0; i < proc->envc; i++) {
            free(proc->envp[i]);
        }
        free(proc->envp);
        proc->envp = NULL;
    }
    proc->envc = 0;
}

void command_init(Command *cmd) {
    cmd->n = 0;
    cmd->procs = NULL;
}

int command_add_proc(Command *cmd) {
    if (cmd->n == 0) {
        cmd->procs = calloc(1, sizeof(Process));
        if (cmd->procs == NULL) return 0;
    } else {
        Process *new_procs = realloc(cmd->procs, (size_t)(cmd->n + 1) * sizeof(Process));
        if (new_procs == NULL) return 0;
        cmd->procs = new_procs;
    }
    cmd->n++;
    if (!process_init(LAST_PROC_ADDR(cmd))) return 0;
    return 1;
}

void command_free(Command *cmd) {
    if (cmd->procs == NULL) return;
    for (int i = 0; i < cmd->n; i++) {
        process_free(&(cmd->procs[i]));
    }
    free(cmd->procs);
    cmd->n = 0;
    cmd->procs = NULL;
}

typedef enum parser_mode_e {
    NO_PROC,
    VAR_NAME,
    EQ,
    VARS,
    ARGS,
    STDIN_FILENAME,
    STDOUT_FILENAME,
    STD_IN_OUT,
} parser_mode_t;

#define MAX_VAR_NAME 256

typedef struct Parser_s {
    Command *cmd;
    parser_mode_t mode;
    char var_name[MAX_VAR_NAME+1];
} Parser;

int is_var_name(const char *str) {
    if (str == NULL || strlen(str) == 0) return 0;
    char *s;
    if (!isalpha(str[0]) && str[0] != '_' ) return 0;
    for (s = (char *)str + 1; *s != '\0'; s++) {
        if (!isalnum(*s) && *s != '_' ) return 0;
    }
    return 1;
}

int handle_token(void *context, token_type type, const char *str, size_t len) {
    // printf("%d: %s [%ld]\n", type, str, len);
    Parser *parser = context;
    Command *cmd = parser->cmd;
    (void)len;

    switch (parser->mode) {
        case NO_PROC:
            switch (type) {
                case TOKEN_STR:
                    if (strlen(str) > 0) {
                        if (!command_add_proc(cmd)) return 0;
                        if (is_var_name(str)) {
                            parser->mode = VAR_NAME;
                            strncpy(parser->var_name, str, MAX_VAR_NAME);
                            parser->var_name[MAX_VAR_NAME] = '\0';
                        } else {
                            parser->mode = ARGS;
                            if (!process_add_arg(LAST_PROC_ADDR(cmd), str)) return 0;
                        }
                    }
                    break;
                case TOKEN_FINISH:
                    break;
                default:
                    return 0;
            }
            break;
        case VAR_NAME:
            switch (type) {
                case TOKEN_STR:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), parser->var_name)) return 0;
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), str)) return 0;
                    parser->mode = ARGS;
                    break;
                case TOKEN_EQ:
                    parser->mode = EQ;
                    break;
                case TOKEN_PIPE:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), parser->var_name)) return 0;
                    parser->mode = NO_PROC;
                    break;
                case TOKEN_FROM:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), parser->var_name)) return 0;
                    parser->mode = STDIN_FILENAME;
                    break;
                case TOKEN_TO:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), parser->var_name)) return 0;
                    parser->mode = STDOUT_FILENAME;
                    break;
                case TOKEN_FINISH:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), parser->var_name)) return 0;
                    parser->mode = ARGS;
                    break;
                default:
                    return 0;
            }
            break;
        case EQ:
            switch (type) {
                case TOKEN_STR:
                    if (!process_add_var(LAST_PROC_ADDR(cmd), parser->var_name, str)) return 0;
                    parser->mode = VARS;
                    break;
                default:
                    return 0;
            }
            break;
        case VARS:
            switch (type) {
                case TOKEN_STR:
                    if (strlen(str) > 0) {
                        if (is_var_name(str)) {
                            parser->mode = VAR_NAME;
                            strncpy(parser->var_name, str, MAX_VAR_NAME);
                            parser->var_name[MAX_VAR_NAME] = '\0';
                        } else {
                            parser->mode = ARGS;
                            if (!process_add_arg(LAST_PROC_ADDR(cmd), str)) return 0;
                        }
                    }
                    break;
                default:
                    return 0;
            }
            break;
        case ARGS:
            switch (type) {
                case TOKEN_STR:
                    if (!process_add_arg(LAST_PROC_ADDR(cmd), str)) return 0;
                    break;
                case TOKEN_PIPE:
                    parser->mode = NO_PROC;
                    break;
                case TOKEN_FROM:
                    parser->mode = STDIN_FILENAME;
                    break;
                case TOKEN_TO:
                    parser->mode = STDOUT_FILENAME;
                    break;
                case TOKEN_FINISH:
                    break;
                default:
                    return 0;
            }
            break;
        case STDIN_FILENAME:
            switch (type) {
                case TOKEN_STR:
                    parser->mode = STD_IN_OUT;
                    if (!process_stdin(LAST_PROC_ADDR(cmd), str)) return 0;
                    break;
                default:
                    return 0;
            }
            break;
        case STDOUT_FILENAME:
            switch (type) {
                case TOKEN_STR:
                    parser->mode = STD_IN_OUT;
                    if (!process_stdout(LAST_PROC_ADDR(cmd), str)) return 0;
                    break;
                default:
                    return 0;
            }
            break;
        case STD_IN_OUT:
            switch (type) {
                case TOKEN_PIPE:
                    parser->mode = NO_PROC;
                    break;
                case TOKEN_FROM:
                    parser->mode = STDIN_FILENAME;
                    break;
                case TOKEN_TO:
                    parser->mode = STDOUT_FILENAME;
                    break;
                case TOKEN_FINISH:
                    break;
                default:
                    return 0;
            }
            break;
    }

    return 1;
}

int parse_line(const char *line, Command *cmd) {
    command_free(cmd);
    Parser parser = {.cmd = cmd, .mode = NO_PROC};

    const parse_result_t parse_result = lexer_parse(line, handle_token, &parser);

    if (parse_result.code != PARSE_OK) {
        return 0;
    }

    return 1;
}
