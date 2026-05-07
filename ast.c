#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

struct expr *expr_create(expr_kind_t kind, struct expr *left, struct expr *right)
{
    struct expr *e = malloc(sizeof(*e));
    e->kind = kind;
    e->left = left;
    e->right = right;
    e->name = NULL;
    e->str_val = NULL;
    e->args = NULL;
    e->next = NULL;
    return e;
}

struct expr *expr_create_ident(char *name)
{
    struct expr *e = expr_create(EXPR_IDENT, NULL, NULL);
    e->name = strdup(name);
    return e;
}

struct expr *expr_create_int(int val)
{
    struct expr *e = expr_create(EXPR_INT, NULL, NULL);
    e->int_val = val;
    return e;
}

struct expr *expr_create_char(char val)
{
    struct expr *e = expr_create(EXPR_CHAR, NULL, NULL);
    e->char_val = val;
    return e;
}

struct expr *expr_create_string(char *val)
{
    struct expr *e = expr_create(EXPR_STRING, NULL, NULL);
    e->str_val = strdup(val);
    return e;
}

struct expr *expr_create_bool(int val)
{
    struct expr *e = expr_create(EXPR_BOOL, NULL, NULL);
    e->bool_val = val;
    return e;
}

struct type *type_create(type_kind_t kind, struct type *subtype, int size)
{
    struct type *t = malloc(sizeof(*t));
    t->kind = kind;
    t->subtype = subtype;
    t->array_size = size;
    t->params = NULL;
    t->return_type = NULL;
    return t;
}

struct param *param_create(char *name, struct type *type, struct param *next)
{
    struct param *p = malloc(sizeof(*p));
    p->name = strdup(name);
    p->type = type;
    p->next = next;
    return p;
}

struct stmt *stmt_create(stmt_kind_t kind)
{
    struct stmt *s = malloc(sizeof(*s));
    s->kind = kind;
    s->expr = NULL;
    s->expr2 = NULL;
    s->expr3 = NULL;
    s->body = NULL;
    s->else_body = NULL;
    s->next = NULL;
    s->decl = NULL;
    return s;
}

struct decl *decl_create(decl_kind_t kind, char *name)
{
    struct decl *d = malloc(sizeof(*d));
    d->kind = kind;
    d->name = strdup(name);
    d->type = NULL;
    d->value = NULL;
    d->array_values = NULL;
    d->body = NULL;
    d->params = NULL;
    d->next = NULL;
    return d;
}

static void print_indent(int indent)
{
    for (int i = 0; i < indent; i++)
        printf("    ");
}

void type_print(struct type *t)
{
    if (!t)
        return;
    switch (t->kind)
    {
    case TYPE_INTEGER:
        printf("integer");
        break;
    case TYPE_BOOLEAN:
        printf("boolean");
        break;
    case TYPE_CHAR:
        printf("char");
        break;
    case TYPE_STRING:
        printf("string");
        break;
    case TYPE_VOID:
        printf("void");
        break;
    case TYPE_ARRAY:
        if (t->array_size > 0)
            printf("array [%d] ", t->array_size);
        else
            printf("array [] ");
        type_print(t->subtype);
        break;
    case TYPE_FUNCTION:
        printf("function ");
        type_print(t->return_type);
        break;
    }
}

void param_print(struct param *p)
{
    while (p)
    {
        printf("%s: ", p->name);
        type_print(p->type);
        if (p->next)
            printf(", ");
        p = p->next;
    }
}

void expr_print(struct expr *e)
{
    if (!e)
        return;
    switch (e->kind)
    {
    case EXPR_ADD:
        expr_print(e->left);
        printf(" + ");
        expr_print(e->right);
        break;
    case EXPR_SUB:
        expr_print(e->left);
        printf(" - ");
        expr_print(e->right);
        break;
    case EXPR_MUL:
        expr_print(e->left);
        printf(" * ");
        expr_print(e->right);
        break;
    case EXPR_DIV:
        expr_print(e->left);
        printf(" / ");
        expr_print(e->right);
        break;
    case EXPR_MOD:
        expr_print(e->left);
        printf(" %% ");
        expr_print(e->right);
        break;
    case EXPR_EXP:
        expr_print(e->left);
        printf("^");
        expr_print(e->right);
        break;
    case EXPR_EQ:
        expr_print(e->left);
        printf(" == ");
        expr_print(e->right);
        break;
    case EXPR_NEQ:
        expr_print(e->left);
        printf(" != ");
        expr_print(e->right);
        break;
    case EXPR_LT:
        expr_print(e->left);
        printf(" < ");
        expr_print(e->right);
        break;
    case EXPR_LE:
        expr_print(e->left);
        printf(" <= ");
        expr_print(e->right);
        break;
    case EXPR_GT:
        expr_print(e->left);
        printf(" > ");
        expr_print(e->right);
        break;
    case EXPR_GE:
        expr_print(e->left);
        printf(" >= ");
        expr_print(e->right);
        break;
    case EXPR_AND:
        expr_print(e->left);
        printf(" && ");
        expr_print(e->right);
        break;
    case EXPR_OR:
        expr_print(e->left);
        printf(" || ");
        expr_print(e->right);
        break;
    case EXPR_NOT:
        printf("!");
        expr_print(e->left);
        break;
    case EXPR_NEG:
        printf("-");
        expr_print(e->left);
        break;
    case EXPR_INC:
        expr_print(e->left);
        printf("++");
        break;
    case EXPR_DEC:
        expr_print(e->left);
        printf("--");
        break;
    case EXPR_ASSIGN:
        expr_print(e->left);
        printf(" = ");
        expr_print(e->right);
        break;
    case EXPR_IDENT:
        printf("%s", e->name);
        break;
    case EXPR_INT:
        printf("%d", e->int_val);
        break;
    case EXPR_CHAR:
        printf("'%c'", e->char_val);
        break;
    case EXPR_STRING:
        printf("%s", e->str_val);
        break;
    case EXPR_BOOL:
        printf("%s", e->bool_val ? "true" : "false");
        break;
    case EXPR_CALL:
        printf("%s(", e->name);
        struct expr *arg = e->args;
        while (arg)
        {
            expr_print(arg);
            if (arg->next)
                printf(", ");
            arg = arg->next;
        }
        printf(")");
        break;
    case EXPR_SUBSCRIPT:
        printf("%s[", e->name);
        expr_print(e->left);
        printf("]");
        break;
    }
}

void stmt_print(struct stmt *s, int indent)
{
    while (s)
    {
        switch (s->kind)
        {
        case STMT_EXPR:
            print_indent(indent);
            expr_print(s->expr);
            printf(";\n");
            break;
        case STMT_RETURN:
            print_indent(indent);
            printf("return");
            if (s->expr)
            {
                printf(" ");
                expr_print(s->expr);
            }
            printf(";\n");
            break;
        case STMT_PRINT:
            print_indent(indent);
            printf("print ");
            struct expr *e = s->expr;
            while (e)
            {
                expr_print(e);
                if (e->next)
                    printf(", ");
                e = e->next;
            }
            printf(";\n");
            break;
        case STMT_IF:
            print_indent(indent);
            printf("if(");
            expr_print(s->expr);
            printf(") {\n");
            stmt_print(s->body, indent + 1);
            print_indent(indent);
            printf("}\n");
            break;
        case STMT_IF_ELSE:
            print_indent(indent);
            printf("if(");
            expr_print(s->expr);
            printf(") {\n");
            stmt_print(s->body, indent + 1);
            print_indent(indent);
            printf("} else {\n");
            stmt_print(s->else_body, indent + 1);
            print_indent(indent);
            printf("}\n");
            break;
        case STMT_FOR:
            print_indent(indent);
            printf("for(");
            expr_print(s->expr);
            printf("; ");
            expr_print(s->expr2);
            printf("; ");
            expr_print(s->expr3);
            printf(") {\n");
            stmt_print(s->body, indent + 1);
            print_indent(indent);
            printf("}\n");
            break;
        case STMT_BLOCK:
            stmt_print(s->body, indent);
            break;
        case STMT_DECL:
            decl_print(s->decl, indent);
            break;
        }
        s = s->next;
    }
}

void decl_print(struct decl *d, int indent)
{
    while (d)
    {
        print_indent(indent);
        printf("%s: ", d->name);
        type_print(d->type);
        if (d->kind == DECL_FUNC)
        {
            printf(" (");
            param_print(d->params);
            printf(") = {\n");
            stmt_print(d->body, indent + 1);
            print_indent(indent);
            printf("}\n\n");
        }
        else if (d->kind == DECL_PROTO)
        {
            printf(" (");
            param_print(d->params);
            printf(");\n");
        }
        else
        {
            if (d->value)
            {
                printf(" = ");
                expr_print(d->value);
            }
            else if (d->array_values)
            {
                printf(" = {");
                struct expr *e = d->array_values;
                while (e)
                {
                    expr_print(e);
                    if (e->next)
                        printf(", ");
                    e = e->next;
                }
                printf("}");
            }
            printf(";\n");
        }
        d = d->next;
    }
}