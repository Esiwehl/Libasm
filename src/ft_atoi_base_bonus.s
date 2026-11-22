%define STR         rdi
%define BASE        rsi
%define BLEN        rdx
%define IDX         rcx
%define CUR_CHAR    r8b
%define SIGN        r9
%define RES         rax

%macro CHECK_SPACES 2
    cmp %1, ' '
    je %2

    cmp %1, 9
    jb %%.done

    cmp %1, 13
    jbe %2
%%.done:
%endmacro 

%macro CMP 3
    cmp %1, %2
    je %3
%endmacro

global ft_atoi_base

section .text

ft_atoi_base:
    CMP STR, 0, .invalid
    CMP BASE, 0, .invalid

    xor IDX, IDX
    xor BLEN, BLEN

.validate:
    mov CUR_CHAR, byte [BASE + BLEN]
    CMP CUR_CHAR, 0, .validation_completed

    CMP CUR_CHAR, '+', .invalid
    CMP CUR_CHAR, '-', .invalid
    CHECK_SPACES CUR_CHAR, .invalid

    lea IDX, [BLEN + 1]

.check_dups:
    cmp byte [BASE + IDX], 0
    je .inc_base_char

    cmp CUR_CHAR, byte [BASE + IDX]
    je .invalid

    inc IDX
    jmp .check_dups

.inc_base_char:
    inc BLEN
    jmp .validate

.invalid:
    ret

.validation_completed:
    mov rax, 22
    ret