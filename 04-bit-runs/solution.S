.intel_syntax noprefix
.text
.globl bit_runs
.type bit_runs, @function
bit_runs:
    mov rdx, rdi
    shr rdx, 1
    not rdx
    and rdi, rdx
    xor eax, eax
    test rdi, rdi
    jz .done
.loop:
    lea rdx, [rdi - 1]
    inc eax
    and rdi, rdx
    jnz .loop
.done:
    ret
.size bit_runs, .-bit_runs
.section .note.GNU-stack,"",@progbits
