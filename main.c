#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "./library/help.h"
#include "./library/hashmap.h"
#include "./library/lexer.h"
#include "./library/parser.h"

/* ===================== Types ===================== */

// typedef enum
// {
//     VAL_NUMBER,
//     VAL_STRING,
//     VAL_BOOL,
//     VAL_NULL,
//     VAL_FUNCTION, // user defined
//     VAL_NATIVE    // C native
// } ValueType;

// typedef struct Env Env;
// typedef struct Value Value;

// struct Value
// {
//     ValueType type;
//     union
//     {
//         double number;
//         char *string;
//         int boolean;
//         struct
//         {
//             char **params;
//             int param_count;
//             ASTNode *body;
//             Env *closure;
//         } func;
//         struct
//         {
//             Value (*fn)(int argc, Value *argv);
//         } native;
//     } val;
// };

// struct Env
// {
//     Env *parent;
//     struct hashmap *vars;
// };

// /* forward declarations */
// static Value eval(ASTNode *node, Env *env);

// /* ===================== Utilities ===================== */

// static uint64_t str_hash(const void *item, uint64_t s0, uint64_t s1)
// {
//     const char *key = *(char *const *)item;
//     return hashmap_sip(key, strlen(key), s0, s1);
// }
// static int str_cmp(const void *a, const void *b, void *udata)
// {
//     const char *ka = *(char *const *)a;
//     const char *kb = *(char *const *)b;
//     return strcmp(ka, kb);
// }
// static void str_free(void *item)
// {
//     /* key is strdup’d below */
//     free(*(char **)item);
// }

// static Env *env_new(Env *parent)
// {
//     Env *e = calloc(1, sizeof(Env));
//     e->parent = parent;
//     e->vars = hashmap_new(sizeof(struct {char *key; Value val; }), 0,
//                           0, 0,
//                           str_hash,
//                           str_cmp,
//                           str_free,
//                           NULL);
//     return e;
// }

// static void env_set(Env *e, const char *name, Value v)
// {
//     struct
//     {
//         char *key;
//         Value val;
//     } entry;
//     entry.key = strdup(name);
//     entry.val = v;
//     hashmap_set(e->vars, &entry);
// }

// static bool env_get(Env *e, const char *name, Value *out)
// {
//     struct
//     {
//         char *key;
//         Value as;
//     } lookup = {(char *)name};
//     const void *found = hashmap_get(e->vars, &lookup);
//     if (found)
//     {
//         *out = ((typeof(lookup) *)found)->as;
//         return true;
//     }
//     if (e->parent)
//         return env_get(e->parent, name, out);
//     return false;
// }

// /* helpers to make values */
// static Value make_number(double n)
// {
//     Value v = {VAL_NUMBER};
//     v.val.number = n;
//     return v;
// }
// static Value make_string(const char *s)
// {
//     Value v = {VAL_STRING};
//     v.val.string = strdup(s);
//     return v;
// }
// static Value make_bool(int b)
// {
//     Value v = {VAL_BOOL};
//     v.val.boolean = b;
//     return v;
// }
// static Value make_null()
// {
//     Value v = {VAL_NULL};
//     return v;
// }

// /* ===================== Evaluation ===================== */

// static Value eval_binary(ASTNode *node, Env *env)
// {
//     Value left = eval(node->data.binary.left, env);
//     Value right = eval(node->data.binary.right, env);
//     if (left.type != VAL_NUMBER || right.type != VAL_NUMBER)
//     {
//         fprintf(stderr, "Runtime error: binary op on non-number\n");
//         return make_null();
//     }
//     double a = left.val.number, b = right.val.number;
//     if (strcmp(node->data.binary.op, "+") == 0)
//         return make_number(a + b);
//     if (strcmp(node->data.binary.op, "-") == 0)
//         return make_number(a - b);
//     if (strcmp(node->data.binary.op, "*") == 0)
//         return make_number(a * b);
//     if (strcmp(node->data.binary.op, "/") == 0)
//         return make_number(a / b);
//     fprintf(stderr, "Unknown operator %s\n", node->data.binary.op);
//     return make_null();
// }

// static Value eval(ASTNode *node, Env *env)
// {
//     switch (node->type)
//     {
//     case PROGRAM:
//     {
//         Value val;
//         for (int i = 0; i < node->data.block.stmt_count; i++)
//             val = eval(node->data.block.statements[i], env);
//         return val;
//     }
//     case CALL:
//     {
//         print_ast(node);
//         return make_null();
//     }
//     case LITERAL:
//         /* number or string stored directly */
//         /* we used a union with .number or .string in parser */
//         if (node->data.string)
//             return make_string(node->data.string);
//         else
//             return make_number(node->data.number);

//     case IDENT:
//     {
//         Value v;
//         if (!env_get(env, node->data.ident, &v))
//         {
//             fprintf(stderr, "Undefined variable '%s'\n", node->data.ident);
//             return make_null();
//         }
//         return v;
//     }

//     case VAR_DECL:
//     {
//         Value val = eval(node->data.assign.value, env);
//         env_set(env, node->data.assign.name, val);
//         return val;
//     }
//     case ASSIGN:
//     {
//         Value val = eval(node->data.assign.value, env);
//         env_set(env, node->data.assign.name, val);
//         return val;
//     }

//     case BINARY:
//         return eval_binary(node, env);

//     default:
//         fprintf(stderr, "Eval: unhandled AST node %d\n", node->type);
//         return make_null();
//     }
// }

// /* ===================== Native functions ===================== */

// static Value native_print(int argc, Value *argv)
// {
//     for (int i = 0; i < argc; i++)
//     {
//         if (argv[i].type == VAL_NUMBER)
//             printf("%g ", argv[i].val.number);
//         else if (argv[i].type == VAL_STRING)
//             printf("%s ", argv[i].val.string);
//     }
//     printf("\n");
//     return make_null();
// }

// static void register_natives(Env *env)
// {
//     Value v = {VAL_NATIVE};
//     v.val.native.fn = native_print;
//     env_set(env, "print", v);
// }

// /* ===================== Entry ===================== */

// void interpret(ASTNode *root)
// {
//     Env *global = env_new(NULL);
//     register_natives(global);
//     print_value(eval(root, global));
//     hashmap_free(global->vars);
//     free(global);
// }

// void print_value(Value v)
// {
//     switch (v.type)
//     {
//     case VAL_NUMBER:
//         printf("%g", v.val.number);
//         break;

//     case VAL_STRING:
//         if (v.val.string)
//             printf("\"%s\"", v.val.string);
//         else
//             printf("\"\"");
//         break;

//     case VAL_BOOL:
//         printf(v.val.boolean ? "true" : "false");
//         break;

//     case VAL_NULL:
//         printf("null");
//         break;

//     case VAL_FUNCTION:
//         printf("<function (");
//         for (int i = 0; i < v.val.func.param_count; i++)
//         {
//             printf("%s", v.val.func.params[i]);
//             if (i < v.val.func.param_count - 1)
//                 printf(", ");
//         }
//         printf(")>");
//         break;

//     case VAL_NATIVE:
//         printf("<native fn>");
//         break;

//     default:
//         printf("<unknown>");
//         break;
//     }
// }

char *readfile(char *name)
{
    FILE *f = fopen(name, "r");
    if (!f)
    {
        fprintf(stderr, "cannot open file: %s\n", name);
        exit(EXIT_FAILURE);
    }
    char buf[512];
    str *data = cstr(1024);
    if (!data)
    {
        fprintf(stderr, "buffer alocation failed while reading file ");
        exit(EXIT_FAILURE);
    }
    while (fgets(buf, sizeof(buf), f))
        astr(data, buf);
    fclose(f);
    return data->data;
}

void run(char *code)
{
    str *data = cstr(100);
    astr(data, code);
    // readfile("code.ec");
    int len = 0;
    Token **tokens = Lexer(data, &len);
    if (!tokens)
    {
        fprintf(stderr, "Lexer failed");
        exit(EXIT_FAILURE);
    }

    printf("Tokens:\n");
    parr(tokens, len);

    printf("\nAST:\n");
    ASTNode ast = parse_program(tokens, len);
    print_ast(&ast, 0);

    printf("\nEVAL:\n");
    // interpret(&ast);

    free_ast(&ast);
    /* free tokens (strings already moved where needed) */
    free_lexer(tokens, len);

    rstr(data);
}

int main()
{
    run(readfile("code.ec"));

    return 0;
}
