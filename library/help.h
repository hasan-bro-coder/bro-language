#ifndef HELP_H
#define HELP_H

typedef struct
{
    int cap;
    int len;
    char *data;
} str;

// Create a new string with initial capacity
str *cstr(int initial_cap);

// Free the string
void rstr(str *s);

// Append a single character
void ach(str *s, char c);

// Append a C-string
void astr(str *s, const char *src);

// void parr(str **arr, int n);

#endif

