#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "./library/hashmap.h"
#include "./language/lexer.h"
#include "./language/parser.h"
#include "./language/eval.h"

/* ---------------- I/O helpers ---------------- */

char *readfile(char *name)
{
    FILE *f = fopen(name, "r");
    if (!f)
    {
        fprintf(stderr, "cannot open %s\n", name);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(length + 1);
    if (!data)
    {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(f);
        exit(1);
    }

    fread(data, 1, length, f);
    data[length] = '\0';
    fclose(f);
    return data;
}

void run(char *code)
{
    int len = 0;
    printf("Tokens:\n");
    Token **tokens = Lexer(code, strlen(code), &len);
    if (!tokens)
    {
        fprintf(stderr, "Lexer failed");
        exit(1);
    }
    parr(tokens, len);
    printf("\nAST:\n");
    ASTNode ast = {0};
    ast = parse_program(tokens, len);
    print_ast(&ast, 0);
    printf("\nEVAL:\n");
    Env *global = env_new(NULL);

    interpret(&ast, global);
    free_ast(&ast);
    free_lexer(tokens, len);
}

int main()
{
    char *code = readfile("code.bro");
    printf("%s", code);
    run(code);
    free(code);
    return 0;
}
