.intel_syntax noprefix
.text
.globl add_clamped
.type add_clamped, @function
add_clamped:
    xor eax, eax
    test rdx, rdx
    jz .done
.loop:
    movsx ecx, word ptr [rdi]
    movsx r8d, word ptr [rsi]
    add ecx, r8d
    cmp ecx, 32767
    jg .high
    cmp ecx, -32768
    jge .store
    mov ecx, -32768
    inc rax
    jmp .store
.high:
    mov ecx, 32767
    inc rax
.store:
    mov word ptr [rdi], cx
    add rdi, 2
    add rsi, 2
    dec rdx
    jnz .loop
.done:
    ret
.size add_clamped, .-add_clamped
.section .note.GNU-stack,"",@progbits
