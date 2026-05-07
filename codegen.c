#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "ast.h"

static FILE *output;
static int label_count = 0;

int new_label() { return label_count++; }

void emit(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(output, fmt, args);
    va_end(args);
    fprintf(output, "\n");
}

// Stack offset tracker
#define MAX_LOCALS 256
typedef struct {
    char *name;
    int offset;
} local_t;

static local_t locals[MAX_LOCALS];
static int local_count = 0;
static int stack_offset = 0;

void locals_reset() {
    local_count = 0;
    stack_offset = 0;
}

int locals_add(char *name) {
    stack_offset += 8;
    locals[local_count].name = strdup(name);
    locals[local_count].offset = -stack_offset;
    local_count++;
    return -stack_offset;
}

int locals_lookup(char *name) {
    for(int i = local_count - 1; i >= 0; i--) {
        if(strcmp(locals[i].name, name) == 0)
            return locals[i].offset;
    }
    return 0;
}

// String literals
static char *str_values[256];
static int str_count = 0;

char *register_string(char *s) {
    char *label = malloc(32);
    sprintf(label, ".LS%d", str_count);
    str_values[str_count] = strdup(s);
    str_count++;
    return label;
}

void codegen_expr(struct expr *e) {
    if(!e) return;

    switch(e->kind) {
        case EXPR_INT:
            emit("    movq $%d, %%rax", e->int_val);
            break;

        case EXPR_BOOL:
            emit("    movq $%d, %%rax", e->bool_val ? 1 : 0);
            break;

        case EXPR_STRING: {
            char *label = register_string(e->str_val);
            emit("    leaq %s(%%rip), %%rax", label);
            break;
        }

        case EXPR_IDENT: {
            int off = locals_lookup(e->name);
            if(off != 0)
                emit("    movq %d(%%rbp), %%rax", off);
            else
                emit("    movq %s(%%rip), %%rax", e->name);
            break;
        }

        case EXPR_ASSIGN: {
            codegen_expr(e->right);
            if(e->left->kind == EXPR_IDENT) {
                int off = locals_lookup(e->left->name);
                if(off != 0)
                    emit("    movq %%rax, %d(%%rbp)", off);
                else
                    emit("    movq %%rax, %s(%%rip)", e->left->name);
            }
            break;
        }

        case EXPR_ADD:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    addq %%rbx, %%rax");
            break;

        case EXPR_SUB:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    subq %%rax, %%rbx");
            emit("    movq %%rbx, %%rax");
            break;

        case EXPR_MUL:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    imulq %%rbx, %%rax");
            break;

        case EXPR_DIV:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    movq %%rax, %%rbx");
            emit("    popq %%rax");
            emit("    cqto");
            emit("    idivq %%rbx");
            break;

        case EXPR_MOD:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    movq %%rax, %%rbx");
            emit("    popq %%rax");
            emit("    cqto");
            emit("    idivq %%rbx");
            emit("    movq %%rdx, %%rax");
            break;

        case EXPR_EXP: {
            int loop_label = new_label();
            int end_label = new_label();
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    movq %%rax, %%rcx");
            emit("    popq %%rbx");
            emit("    movq $1, %%rax");
            emit(".Lexp%d:", loop_label);
            emit("    cmpq $0, %%rcx");
            emit("    jle .Lexp%d", end_label);
            emit("    imulq %%rbx, %%rax");
            emit("    decq %%rcx");
            emit("    jmp .Lexp%d", loop_label);
            emit(".Lexp%d:", end_label);
            break;
        }

        case EXPR_NEG:
            codegen_expr(e->left);
            emit("    negq %%rax");
            break;

        case EXPR_INC: {
            int off = locals_lookup(e->left->name);
            if(off != 0) {
                emit("    movq %d(%%rbp), %%rax", off);
                emit("    incq %%rax");
                emit("    movq %%rax, %d(%%rbp)", off);
            }
            break;
        }

        case EXPR_DEC: {
            int off = locals_lookup(e->left->name);
            if(off != 0) {
                emit("    movq %d(%%rbp), %%rax", off);
                emit("    decq %%rax");
                emit("    movq %%rax, %d(%%rbp)", off);
            }
            break;
        }

        case EXPR_EQ: case EXPR_NEQ:
        case EXPR_LT: case EXPR_LE:
        case EXPR_GT: case EXPR_GE: {
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    cmpq %%rax, %%rbx");
            emit("    movq $0, %%rax");
            if(e->kind == EXPR_EQ)       emit("    sete %%al");
            else if(e->kind == EXPR_NEQ) emit("    setne %%al");
            else if(e->kind == EXPR_LT)  emit("    setl %%al");
            else if(e->kind == EXPR_LE)  emit("    setle %%al");
            else if(e->kind == EXPR_GT)  emit("    setg %%al");
            else if(e->kind == EXPR_GE)  emit("    setge %%al");
            emit("    movzbq %%al, %%rax");
            break;
        }

        case EXPR_AND:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    andq %%rbx, %%rax");
            break;

        case EXPR_OR:
            codegen_expr(e->left);
            emit("    pushq %%rax");
            codegen_expr(e->right);
            emit("    popq %%rbx");
            emit("    orq %%rbx, %%rax");
            break;

        case EXPR_NOT:
            codegen_expr(e->left);
            emit("    cmpq $0, %%rax");
            emit("    sete %%al");
            emit("    movzbq %%al, %%rax");
            break;

        case EXPR_CALL: {
            const char *arg_regs[] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
            struct expr *args[6];
            int i = 0;
            struct expr *tmp = e->args;
            while(tmp && i < 6) { args[i++] = tmp; tmp = tmp->next; }
            for(int j = i-1; j >= 0; j--) {
                codegen_expr(args[j]);
                emit("    pushq %%rax");
            }
            for(int j = 0; j < i; j++) {
                emit("    popq %s", arg_regs[j]);
            }
            emit("    call %s", e->name);
            break;
        }

        case EXPR_SUBSCRIPT: {
            int off = locals_lookup(e->name);
            codegen_expr(e->left);
            emit("    leaq %d(%%rbp), %%rbx", off);
            emit("    movq (%%rbx,%%rax,8), %%rax");
            break;
        }

        default:
            break;
    }
}

void codegen_stmt(struct stmt *s, int func_end_label) {
    while(s) {
        switch(s->kind) {
            case STMT_EXPR:
                codegen_expr(s->expr);
                break;

            case STMT_RETURN:
                if(s->expr) codegen_expr(s->expr);
                else emit("    movq $0, %%rax");
                emit("    jmp .Lend%d", func_end_label);
                break;

            case STMT_PRINT: {
                struct expr *e = s->expr;
                while(e) {
                    codegen_expr(e);
                    emit("    movq %%rax, %%rdi");
                    emit("    call bminor_print_integer");
                    e = e->next;
                }
                break;
            }

            case STMT_IF: {
                int else_label = new_label();
                codegen_expr(s->expr);
                emit("    cmpq $0, %%rax");
                emit("    je .Lelse%d", else_label);
                codegen_stmt(s->body, func_end_label);
                emit(".Lelse%d:", else_label);
                break;
            }

            case STMT_IF_ELSE: {
                int else_label = new_label();
                int end_label = new_label();
                codegen_expr(s->expr);
                emit("    cmpq $0, %%rax");
                emit("    je .Lelse%d", else_label);
                codegen_stmt(s->body, func_end_label);
                emit("    jmp .Lend%d", end_label);
                emit(".Lelse%d:", else_label);
                codegen_stmt(s->else_body, func_end_label);
                emit(".Lend%d:", end_label);
                break;
            }

            case STMT_FOR: {
                int loop_label = new_label();
                int end_label = new_label();
                if(s->expr) codegen_expr(s->expr);
                emit(".Lloop%d:", loop_label);
                if(s->expr2) {
                    codegen_expr(s->expr2);
                    emit("    cmpq $0, %%rax");
                    emit("    je .Lend%d", end_label);
                }
                codegen_stmt(s->body, func_end_label);
                if(s->expr3) codegen_expr(s->expr3);
                emit("    jmp .Lloop%d", loop_label);
                emit(".Lend%d:", end_label);
                break;
            }

            case STMT_BLOCK:
                codegen_stmt(s->body, func_end_label);
                break;

            case STMT_DECL:
                if(s->decl) {
                    int off = locals_add(s->decl->name);
                    if(s->decl->value) {
                        codegen_expr(s->decl->value);
                        emit("    movq %%rax, %d(%%rbp)", off);
                    } else {
                        emit("    movq $0, %d(%%rbp)", off);
                    }
                }
                break;
        }
        s = s->next;
    }
}

void codegen_decl(struct decl *d) {
    while(d) {
        switch(d->kind) {
            case DECL_VAR:
                emit(".globl %s", d->name);
                emit(".data");
                if(d->value && d->value->kind == EXPR_INT)
                    emit("%s: .quad %d", d->name, d->value->int_val);
                else
                    emit("%s: .quad 0", d->name);
                break;

            case DECL_FUNC: {
                int end_label = new_label();
                locals_reset();
                emit(".text");
                emit(".globl %s", d->name);
                emit("%s:", d->name);
                emit("    pushq %%rbp");
                emit("    movq %%rsp, %%rbp");
                emit("    subq $256, %%rsp");
                const char *param_regs[] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
                struct param *p = d->params;
                int pi = 0;
                while(p && pi < 6) {
                    int off = locals_add(p->name);
                    emit("    movq %s, %d(%%rbp)", param_regs[pi], off);
                    p = p->next;
                    pi++;
                }
                codegen_stmt(d->body, end_label);
                emit(".Lend%d:", end_label);
                emit("    movq %%rbp, %%rsp");
                emit("    popq %%rbp");
                emit("    ret");
                emit("");
                break;
            }

            case DECL_PROTO:
                break;
        }
        d = d->next;
    }
}

void codegen_program(struct decl *program, const char *filename) {
    str_count = 0;
    output = fopen(filename, "w");
    if(!output) {
        fprintf(stderr, "Error: cannot open output file %s\n", filename);
        return;
    }
    emit("# B-Minor compiled output");
    emit(".text");
    codegen_decl(program);
    if(str_count > 0) {
        emit(".data");
        for(int i = 0; i < str_count; i++) {
            emit(".LS%d: .string %s", i, str_values[i]);
        }
    }
    fclose(output);
    printf("Assembly written to %s\n", filename);
}