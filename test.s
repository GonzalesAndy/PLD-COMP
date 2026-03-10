    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    movl $3, %eax
    leave
    ret
