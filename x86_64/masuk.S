# Pindah ke segmen kode pengguna 32-bit tanpa meninggalkan mode panjang.
.section .bss
.balign 16
simpan_rsp: .quad 0
.section .text
.code64
.global masuk_edxi, layanan_edxi
masuk_edxi:
    push %rbx
    push %rbp
    push %r12
    push %r13
    push %r14
    push %r15
    mov %rsp, simpan_rsp(%rip)
    pushq $0x23
    pushq $0x407ffff0
    pushq $0x202
    pushq $0x1b
    pushq $0x40000010
    mov $0x23, %ax
    mov %ax, %ds
    mov %ax, %es
    xor %eax, %eax
    xor %ebx, %ebx
    xor %ecx, %ecx
    xor %edx, %edx
    xor %ebp, %ebp
    xor %esi, %esi
    xor %edi, %edi
    iretq

# Gerbang int 0x80. TSS menyediakan tumpukan kernel tersendiri.
layanan_edxi:
    cld
    push %rax
    push %rbx
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %r8
    push %r9
    push %r10
    mov %eax, %edi
    mov %ebx, %esi
    xchg %ecx, %edx
    call tangani_layanan
    test %eax, %eax
    jnz kembali
    pop %r10
    pop %r9
    pop %r8
    pop %rdi
    pop %rsi
    pop %rdx
    pop %rcx
    pop %rbx
    pop %rax
    iretq

# Sebagian pengecualian menyimpan kode galat sebelum alamat kembali.
.global galat_dengan_kode, galat_tanpa_kode
galat_dengan_kode:
    add $8, %rsp
galat_tanpa_kode:
    cld
    cmpw $0x1b, 8(%rsp)
    jne berhenti
    and $-16, %rsp
    lea pesan_galat(%rip), %rdi
    call cetak
kembali:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    mov simpan_rsp(%rip), %rsp
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rbp
    pop %rbx
    sti
    ret
.section .rodata
pesan_galat: .asciz "Aplikasi dihentikan akibat pengecualian CPU.\n"
.section .note.GNU-stack,"",@progbits
