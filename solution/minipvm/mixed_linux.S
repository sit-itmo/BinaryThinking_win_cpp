.intel_syntax noprefix
.text
.globl PvmMixed
.type PvmMixed, @function
PvmMixed:
    .cfi_startproc
    mov rax, rdi
    add rax, 3
.globl PvmAddSite
.type PvmAddSite, @object
PvmAddSite:
    .byte 0x0f, 0x0b, 0x01, 0x07
.size PvmAddSite, 4
    lea rax, [rax + rax * 2]
.globl PvmXorSite
.type PvmXorSite, @object
PvmXorSite:
    .byte 0x0f, 0x0b, 0x02, 0x12
.size PvmXorSite, 4
    sub rax, 1
    ret
    .cfi_endproc
.size PvmMixed, .-PvmMixed
.section .note.GNU-stack,"",@progbits
