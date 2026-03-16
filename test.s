    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $32, %rsp
    movl $0, -12(%rbp)
    movq -12(%rbp), %rax
    movq %rax, -24(%rbp)
    movq -24(%rbp), %rax
    movq %rax, -8(%rbp)
    movl $0, -28(%rbp)
    movl -28(%rbp), %eax
    leave
    ret
main_BB_0:
    leave
    ret
