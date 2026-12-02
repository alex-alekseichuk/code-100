#pragma once

extern int str_split(const char *str, char *tokens[], int size);

extern char **malloc_split(const char *str, int *out_count);

extern void str_trim_in_place(char *str);
extern char *str_trim_malloc(const char *str);
