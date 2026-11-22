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

    mov SIGN, 1
    xor RES, RES
    xor IDX, IDX
    xor BLEN, BLEN

.validate:
    mov CUR_CHAR, byte [BASE + BLEN]
    CMP CUR_CHAR, 0, .validate_baselen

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

.validate_baselen:
    cmp BLEN, 2
    jb .invalid

.skip_spaces:
    mov CUR_CHAR, [STR]
    CHECK_SPACES CUR_CHAR, .increment_str
    jmp .check_sign

.increment_str:
    inc STR
    jmp .skip_spaces

.check_sign:
    CMP CUR_CHAR, '-', .minus

    CMP CUR_CHAR, '+'
    jne .get_value

    inc STR
    jmp .get_value

.minus:
    INC STR
    mov SIGN, -1

.get_value:
    mov CUR_CHAR, [STR]
    test CUR_CHAR, CUR_CHAR
    jz .done

    xor IDX, IDX

.find_value:
    cmp IDX, BLEN
    jae .done

    CMP CUR_CHAR, [BASE + IDX], .convert

    inc IDX
    jmp .find_value

.convert:
    imul RES, BLEN
    add RES, IDX

    inc STR
    jmp .get_value

.done:
    imul RES, SIGN
    ret

.invalid:
    xor RES, RES
    ret

%undef STR
%undef BASE
%undef BLEN
%undef IDX
%undef CUR_CHAR
%undef SIGN
%undef RES