    .globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    subq $112, %rsp
    movabsq $4609434218613702656, %rax
    movq %rax, %xmm0
    movsd %xmm0, -16(%rbp)
    movl -16(%rbp), %eax
    negl %eax
    movl %eax, -24(%rbp)
    movsd -24(%rbp), %xmm0
    movsd %xmm0, -8(%rbp)
    movabsq $0, %rax
    movq %rax, %xmm0
    movsd %xmm0, -40(%rbp)
    movsd -40(%rbp), %xmm0
    movsd %xmm0, -32(%rbp)
    movabsq $4612811918334230528, %rax
    movq %rax, %xmm0
    movsd %xmm0, -56(%rbp)
    movsd -56(%rbp), %xmm0
    movsd %xmm0, -48(%rbp)
    movl $0, -64(%rbp)
    movl -64(%rbp), %eax
    movl %eax, -60(%rbp)
    movsd -8(%rbp), %xmm0
    ucomisd -32(%rbp), %xmm0
    setb %al
    movzbl %al, %eax
    movl %eax, -68(%rbp)
    cmpl $0, -68(%rbp)
    je  main_BB_1
    jmp main_BB_0
main_BB_0:
    movl $1, -72(%rbp)
    movl -60(%rbp), %eax
    movl -72(%rbp), %ecx
    addl %ecx, %eax
    movl %eax, -76(%rbp)
    movl -76(%rbp), %eax
    movl %eax, -60(%rbp)
    jmp main_BB_1
main_BB_1:
    movsd -48(%rbp), %xmm0
    ucomisd -32(%rbp), %xmm0
    seta %al
    movzbl %al, %eax
    movl %eax, -80(%rbp)
    cmpl $0, -80(%rbp)
    je  main_BB_3
    jmp main_BB_2
main_BB_2:
    movl $2, -84(%rbp)
    movl -60(%rbp), %eax
    movl -84(%rbp), %ecx
    addl %ecx, %eax
    movl %eax, -88(%rbp)
    movl -88(%rbp), %eax
    movl %eax, -60(%rbp)
    jmp main_BB_3
main_BB_3:
    movsd -8(%rbp), %xmm0
    ucomisd -8(%rbp), %xmm0
    setbe %al
    movzbl %al, %eax
    movl %eax, -92(%rbp)
    cmpl $0, -92(%rbp)
    je  main_BB_5
    jmp main_BB_4
main_BB_4:
    movl $4, -96(%rbp)
    movl -60(%rbp), %eax
    movl -96(%rbp), %ecx
    addl %ecx, %eax
    movl %eax, -100(%rbp)
    movl -100(%rbp), %eax
    movl %eax, -60(%rbp)
    jmp main_BB_5
main_BB_5:
    movsd -48(%rbp), %xmm0
    ucomisd -32(%rbp), %xmm0
    setae %al
    movzbl %al, %eax
    movl %eax, -104(%rbp)
    cmpl $0, -104(%rbp)
    je  main_BB_7
    jmp main_BB_6
main_BB_6:
    movl $8, -108(%rbp)
    movl -60(%rbp), %eax
    movl -108(%rbp), %ecx
    addl %ecx, %eax
    movl %eax, -112(%rbp)
    movl -112(%rbp), %eax
    movl %eax, -60(%rbp)
    jmp main_BB_7
main_BB_7:
    movl -60(%rbp), %eax
    leave
    ret
main_BB_8:
    leave
    ret
