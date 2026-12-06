#include "string.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int str_split(char *str, char *tokens[], int size) {
    int count = 0;
    char *token = strtok(str, " \n");
    while (token != NULL && count < size) {
        tokens[count++] = token;
        token = strtok(NULL, " \n");
    }
    return count;
}

char **malloc_split(const char *str, int *out_count) {
    int capacity = 10;
    int count = 0;
    char **result = malloc((size_t)capacity * sizeof(char*));

    const char *start = str;

    while (*str) {
        // skip spaces
        while (*str == ' ') str++;

        if (*str == '\0') break;

        start = str;

        // find word end
        while (*str && *str != ' ') str++;

        size_t len = (size_t)(str - start);

        char *word = malloc(len + 1);
        memcpy(word, start, len);
        word[len] = '\0';

        if (count >= capacity) {
            capacity *= 2;
            result = realloc(result, (size_t)capacity * sizeof(char*));
        }

        result[count++] = word;
    }

    *out_count = count;
    return result;
}

void str_trim_in_place(char *str) {
    char *start = str;
    char *end;

    while (isspace((unsigned char)*start)) {
        start++;
    }

    if (*start == '\0') {
        *str = '\0';
        return;
    }

    end = start + strlen(start) - 1;

    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }

    *(end + 1) = '\0';

    if (start != str) {
        memmove(str, start, (size_t)(end - start + 2));
    }
}

char *str_trim_malloc(const char *str) {
    const char *start = str;
    const char *end;

    while (isspace((unsigned char)*start)) {
        start++;
    }

    if (*start == '\0') {
        char *s = malloc(1);
        if (s == NULL) {
            return NULL;
        }
        s[0] = '\0';
        return s;
    }

    end = start + strlen(start) - 1;

    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }

    size_t n = (size_t)(end - start) + 1;

    char *s = malloc(n + 1);
    if (s == NULL) {
        return NULL;
    }

    memmove(s, start, n);
    s[n] = '\0';

    return s;
}
