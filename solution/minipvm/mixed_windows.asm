.code
PUBLIC PvmMixed
PUBLIC PvmAddSite
PUBLIC PvmXorSite
PvmMixed PROC
    mov rax, rcx
    add rax, 3
PvmAddSite LABEL BYTE
    DB 0Fh, 0Bh, 01h, 07h
    lea rax, [rax + rax * 2]
PvmXorSite LABEL BYTE
    DB 0Fh, 0Bh, 02h, 12h
    sub rax, 1
    ret
PvmMixed ENDP
END
