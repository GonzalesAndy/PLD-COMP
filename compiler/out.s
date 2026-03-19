    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $64, %rsp
    movl $5, -8(%rbp)
    movl -8(%rbp), %eax
    movl %eax, -4(%rbp)
    movl $4, -12(%rbp)
    movl -4(%rbp), %eax
    movl -12(%rbp), %ecx
    cmpl %ecx, %eax
    setg %al
    movzbl %al, %eax
    movl %eax, -16(%rbp)
    cmpl $0, -16(%rbp)
    je  main_BB_2
    jmp main_BB_0
main_BB_0:
    movl $1, -20(%rbp)
    movl -4(%rbp), %eax
    movl -20(%rbp), %ecx
    addl %ecx, %eax
    movl %eax, -24(%rbp)
    movl -24(%rbp), %eax
    movl %eax, -4(%rbp)
    movl $6, -28(%rbp)
    movl -4(%rbp), %eax
    movl -28(%rbp), %ecx
    cmpl %ecx, %eax
    sete %al
    movzbl %al, %eax
    movl %eax, -32(%rbp)
    cmpl $0, -32(%rbp)
    je  main_BB_5
    jmp main_BB_3
main_BB_2:
    movl $1, -52(%rbp)
    movl -4(%rbp), %eax
    movl -52(%rbp), %ecx
    subl %ecx, %eax
    movl %eax, -56(%rbp)
    movl -56(%rbp), %eax
    movl %eax, -4(%rbp)
    jmp main_BB_1
main_BB_1:
    movl $2, -60(%rbp)
    movl -4(%rbp), %eax
    movl -60(%rbp), %ecx
    imull %ecx, %eax
    movl %eax, -64(%rbp)
    movl -64(%rbp), %eax
    movl %eax, -4(%rbp)
    movl -4(%rbp), %eax
    leave
    ret
main_BB_3:
    movl $3, -36(%rbp)
    movl -4(%rbp), %eax
    movl -36(%rbp), %ecx
    imull %ecx, %eax
    movl %eax, -40(%rbp)
    movl -40(%rbp), %eax
    movl %eax, -4(%rbp)
    jmp main_BB_4
main_BB_5:
    movl $2, -44(%rbp)
    movl -4(%rbp), %eax
    movl -44(%rbp), %ecx
    cltd
    idivl %ecx
    movl %eax, -48(%rbp)
    movl -48(%rbp), %eax
    movl %eax, -4(%rbp)
    jmp main_BB_4
main_BB_4:
    jmp main_BB_1
main_BB_6:
    leave
    ret
