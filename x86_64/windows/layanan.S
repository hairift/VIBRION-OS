# Fungsi pengguna dengan konvensi panggilan Windows x64.
# Seluruh bagian ini disalin ke ruang aplikasi dan memakai alamat relatif.
.section .rodata
.global layanan_awal, layanan_akhir, keluaran, tulis, selesai
layanan_awal:
keluaran:
    xor %eax, %eax
    cmp $-11, %ecx
    sete %al
    ret
tulis:
    xor %eax, %eax
    cmp $1, %rcx
    jne gagal
    cmpq $0, 40(%rsp)
    jne gagal
    test %r9, %r9
    jz gagal
    mov %rdx, %r10
    shr $32, %r10
    jnz gagal
    push %rbx
    sub $16, %rsp
    movl $1, (%rsp)
    mov %edx, 4(%rsp)
    mov %r8d, 8(%rsp)
    movl $-1, 12(%rsp)
    mov %esp, %ebx
    mov $47, %eax
    int $0x80
    xor %eax, %eax
    cmp %r8d, 12(%rsp)
    jne akhir
    mov %r8d, (%r9)
    mov $1, %eax
akhir:
    add $16, %rsp
    pop %rbx
gagal:
    ret
selesai:
    mov %ecx, %ebx
    mov $13, %eax
    int $0x80
    ud2
layanan_akhir:
.section .note.GNU-stack,"",@progbits
