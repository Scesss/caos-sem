.intel_syntax noprefix
.text
.globl bounded_dot
.type bounded_dot, @function
bounded_dot:
    xorpd xmm0, xmm0
    movaps xmm4, xmmword ptr [rip + .lo]
    movaps xmm5, xmmword ptr [rip + .hi]
    cmp rdx, 4
    jb .tail
.loop:
    movups xmm1, xmmword ptr [rdi]
    movups xmm2, xmmword ptr [rsi]
    maxps xmm1, xmm4
    minps xmm1, xmm5
    cvtps2pd xmm3, xmm1
    cvtps2pd xmm6, xmm2
    mulpd xmm3, xmm6
    addpd xmm0, xmm3
    movhlps xmm1, xmm1
    movhlps xmm2, xmm2
    cvtps2pd xmm1, xmm1
    cvtps2pd xmm2, xmm2
    mulpd xmm1, xmm2
    addpd xmm0, xmm1
    add rdi, 16
    add rsi, 16
    sub rdx, 4
    cmp rdx, 4
    jae .loop
.tail:
    movhlps xmm1, xmm0
    addsd xmm0, xmm1
    test rdx, rdx
    jz .done
.scalar:
    movss xmm1, dword ptr [rdi]
    maxss xmm1, xmm4
    minss xmm1, xmm5
    cvtss2sd xmm1, xmm1
    cvtss2sd xmm2, dword ptr [rsi]
    mulsd xmm1, xmm2
    addsd xmm0, xmm1
    add rdi, 4
    add rsi, 4
    dec rdx
    jnz .scalar
.done:
    cvtsd2ss xmm0, xmm0
    ret
.size bounded_dot, .-bounded_dot
.section .rodata
.p2align 4
.lo:
    .float -1.0, -1.0, -1.0, -1.0
.hi:
    .float 1.0, 1.0, 1.0, 1.0
.section .note.GNU-stack,"",@progbits
