// #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "help.h"

str *cstr(int initial_cap)
{
    str *s = (str *)malloc(sizeof(str));
    s->cap = initial_cap;
    s->len = 0;
    s->data = (char *)malloc(initial_cap * sizeof(char));
    s->data[0] = '\0';
    return s;
}

void rstr(str *s)
{
    if (s)
    {
        free(s->data);
        free(s);
    }
}

void ach(str *s, char c)
{
    if (s->len + 1 >= s->cap)
    {
        s->cap *= 2;
        s->data = (char *)realloc(s->data, s->cap * sizeof(char));
    }
    s->data[s->len] = c;
    s->len++;
    s->data[s->len] = '\0';
}

void astr(str *s, const char *src)
{
    int src_len = strlen(src);
    while (s->len + src_len + 1 > s->cap)
    {
        s->cap *= 2;
        s->data = (char *)realloc(s->data, s->cap * sizeof(char));
    }
    strcpy(s->data + s->len, src);
    s->len += src_len;
}

// void parr(str **arr, int n) {
//     for (int i = 0; i < n; ++i) {
//         if (arr[i] && arr[i]->data) {
//             printf("%s\n", arr[i]->data);
//         }
//     }
// }