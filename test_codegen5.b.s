# B-Minor compiled output
.text
.text
.globl square
square:
    pushq %rbp
    movq %rsp, %rbp
    subq $256, %rsp
    movq %rdi, -8(%rbp)
    movq -8(%rbp), %rax
    pushq %rax
    movq $2, %rax
    movq %rax, %rcx
    popq %rbx
    movq $1, %rax
.Lexp1:
    cmpq $0, %rcx
    jle .Lexp2
    imulq %rbx, %rax
    decq %rcx
    jmp .Lexp1
.Lexp2:
    jmp .Lend0
.Lend0:
    movq %rbp, %rsp
    popq %rbp
    ret

.text
.globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $256, %rsp
    movq $5, %rax
    pushq %rax
    popq %rdi
    call square
    movq %rax, -8(%rbp)
    movq -8(%rbp), %rax
    jmp .Lend3
.Lend3:
    movq %rbp, %rsp
    popq %rbp
    ret

