#pragma once

#include <stddef.h>

/*
# example:
VAR1=1 /bin/bash -c 'echo $VAR1'|tee /dev/tty|VAR1=2 /bin/bash -c 'echo $VAR1'
1
2
*/

typedef enum token_type {
    TOKEN_STR,
    TOKEN_PIPE, // |
    TOKEN_EQ, // =
    TOKEN_TO, // >
    TOKEN_FROM, // <
    TOKEN_FINISH,
} token_type;

/**
 * Callback to forward next token for processing by the parser.
 * For TOKEN_PIPE, TOKEN_EQ, TOKEN_TO and TOKEN_FROM, str is NULL and len is 0.
 * For TOKEN_STR, str points to a NUL-terminated buffer owned by the lexer;
 * it is only valid during the call, so copy it if the token must be kept.
 */
typedef int (*lexer_callback)(void *context, token_type type, const char *str, size_t len);

typedef enum parse_result_code {
    PARSE_OK = 0,
    PARSE_ERROR = -1,
    PARSE_OPEN_QUOTE = -2,
    PARSE_OPEN_DOUBLE_QUOTE = -3,
    PARSE_TOO_LONG_TOKEN = -4,
    PARSE_PARSER_ERROR = -5,
} parse_result_code;

typedef struct parse_result {
    parse_result_code code;
    size_t index;
} parse_result_t;

parse_result_t lexer_parse(const char *line, lexer_callback callback, void *context);
