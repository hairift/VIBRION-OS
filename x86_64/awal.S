# VIBRION OS - titik masuk Multiboot untuk pengujian x86-64.
.section .multiboot,"a"
.balign 4
.long 0x1badb002, 7, -(0x1badb002 + 7)
.long 0,0,0,0,0
.long 0,1024,768,32

.section .text
.code32
.global _start
_start:
    cli
    cld
    mov $atas_tumpukan, %esp
    cmp $0x2badb002, %eax
    jne gagal
    mov %ebx, %edi

    # Pastikan CPU menyediakan PAE dan mode panjang.
    mov $1, %eax
    cpuid
    test $(1 << 6), %edx
    jz gagal
    mov $0x80000000, %eax
    cpuid
    cmp $0x80000001, %eax
    jb gagal
    mov $0x80000001, %eax
    cpuid
    test $(1 << 29), %edx
    jz gagal

    # Peta identitas 1 GiB pertama dengan 512 halaman besar 2 MiB.
    # Hak akses pengguna dibatasi lagi pada direktori per wilayah.
    mov $(tabel_pdpt + 7), %eax
    mov %eax, tabel_pml4
    mov $(direktori + 3), %eax
    mov %eax, tabel_pdpt
    xor %ecx, %ecx
1:
    mov %ecx, %eax
    shl $21, %eax
    or $0x83, %eax
    mov %eax, direktori(,%ecx,8)
    inc %ecx
    cmp $512, %ecx
    jb 1b

    lgdt penunjuk_gdt
    mov %cr4, %eax
    or $0x20, %eax
    mov %eax, %cr4
    mov $tabel_pml4, %eax
    mov %eax, %cr3
    mov $0xc0000080, %ecx
    rdmsr
    or $0x100, %eax
    wrmsr
    mov %cr0, %eax
    or $0x80000001, %eax
    mov %eax, %cr0
    ljmp $8, $mulai64

gagal:
    mov $'!', %al
    out %al, $0xe9
    hlt
    jmp gagal

.code64
mulai64:
    mov $16, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    mov %edi, %edi
    lea atas_tumpukan(%rip), %rsp
    call inti64
2:
    cli
    hlt
    jmp 2b

.section .data
.balign 8
.global gdt, tabel_pdpt
gdt:
.quad 0, 0x00af9a000000ffff, 0x00cf92000000ffff
.quad 0x00cffa000000ffff, 0x00cff2000000ffff
.quad 0, 0
.quad 0x00affa000000ffff
penunjuk_gdt:
.word penunjuk_gdt - gdt - 1
.long gdt

.section .bss
.balign 4096
tabel_pml4: .skip 4096
tabel_pdpt: .skip 4096
direktori: .skip 4096
.skip 32768
atas_tumpukan:
.section .note.GNU-stack,"",@progbits
