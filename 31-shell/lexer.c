#include <ctype.h>
#include <string.h>
#include "lexer.h"

#define MAX_TOKEN_LEN 1024

typedef enum mode_type {
    WHITESPACE,
    STR,
    QUOTE,
    DOUBLE_QUOTE,
    EQ,
} mode_type;

/**
 * Parse the shell input line.
 * @param line input string of commands delimited by pipes
 * @param callback to be called on the next token parsed
 */
parse_result_t lexer_parse(const char *line, lexer_callback callback, void *context) {
    char token[MAX_TOKEN_LEN+1];
    size_t token_len = 0;
    mode_type mode = WHITESPACE;
    char *start_quote = (char *)line;
    for (char *cur = (char *)line; *cur; ++cur) {
        switch (mode) {
            case WHITESPACE:
                if (isspace((unsigned char)*cur)) continue;
                if (*cur == '|') {
                    if (!callback(context, TOKEN_PIPE, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '<') {
                    if (!callback(context, TOKEN_FROM, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '>') {
                    if (!callback(context, TOKEN_TO, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '\'') {
                    mode = QUOTE;
                    start_quote = cur;
                    token_len=0;
                    continue;
                }
                if (*cur == '"') {
                    mode = DOUBLE_QUOTE;
                    start_quote = cur;
                    token_len=0;
                    continue;
                }
                mode = STR;
                token_len = 0;
                token[token_len++] = *cur;
                continue;
            case STR:
                if (isspace((unsigned char)*cur)) {
                    mode = WHITESPACE;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '=') {
                    mode = EQ;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_EQ, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '|') {
                    mode = WHITESPACE;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_PIPE, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '<') {
                    mode = WHITESPACE;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_FROM, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '>') {
                    mode = WHITESPACE;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_TO, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '\'') {
                    mode = QUOTE;
                    start_quote = cur;
                    continue;
                }
                if (*cur == '"') {
                    mode = DOUBLE_QUOTE;
                    start_quote = cur;
                    continue;
                }
                if (token_len >= MAX_TOKEN_LEN) {
                    return (parse_result_t){.code=PARSE_TOO_LONG_TOKEN, .index=(size_t)(cur - line) - token_len};
                }
                token[token_len++] = *cur;
                continue;
            case EQ:
                if (isspace((unsigned char)*cur)) {
                    mode = WHITESPACE;
                    token_len = 0;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '|') {
                    mode = WHITESPACE;
                    token_len = 0;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_PIPE, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '<') {
                    mode = WHITESPACE;
                    token_len = 0;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_FROM, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '>') {
                    mode = WHITESPACE;
                    token_len = 0;
                    token[token_len] = '\0';
                    if (!callback(context, TOKEN_STR, token, token_len))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    if (!callback(context, TOKEN_TO, NULL, 0))
                        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=(size_t)(cur - line)};
                    continue;
                }
                if (*cur == '\'') {
                    mode = QUOTE;
                    start_quote = cur;
                    token_len=0;
                    continue;
                }
                if (*cur == '"') {
                    mode = DOUBLE_QUOTE;
                    start_quote = cur;
                    token_len=0;
                    continue;
                }
                mode = STR;
                token_len = 0;
                token[token_len++] = *cur;
                continue;
            case QUOTE:
                if (*cur == '\'') {
                    mode = STR;
                    continue;
                }
                if (token_len >= MAX_TOKEN_LEN) {
                    return (parse_result_t){.code=PARSE_TOO_LONG_TOKEN, .index=(size_t)(cur - line) - token_len};
                }
                token[token_len++] = *cur;
                continue;
            case DOUBLE_QUOTE:
                if (*cur == '"') {
                    mode = STR;
                    continue;
                }
                if (token_len >= MAX_TOKEN_LEN) {
                    return (parse_result_t){.code=PARSE_TOO_LONG_TOKEN, .index=(size_t)(cur - line) - token_len};
                }
                token[token_len++] = *cur;
                continue;
        }

        //return (parse_result_t){.code=PARSE_ERROR, .index=(size_t)(cur - line)};
    }

    switch (mode) {
        case WHITESPACE:
            break;
        case STR:
            token[token_len] = '\0';
            if (!callback(context, TOKEN_STR, token, token_len))
                return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=strlen(line) - token_len - 1};
            break;
        case EQ:
            token_len = 0;
            token[token_len] = '\0';
            if (!callback(context, TOKEN_STR, token, token_len))
                return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=strlen(line) - token_len - 1};
            break;
        case QUOTE:
            return (parse_result_t){.code=PARSE_OPEN_QUOTE, .index=(size_t)(start_quote - line)};
        case DOUBLE_QUOTE:
            return (parse_result_t){.code=PARSE_OPEN_DOUBLE_QUOTE, .index=(size_t)(start_quote - line)};
    }

    if (!callback(context, TOKEN_FINISH, NULL, 0))
        return (parse_result_t){.code=PARSE_PARSER_ERROR, .index=0};

    return (parse_result_t){.code=PARSE_OK, .index=0};
}
