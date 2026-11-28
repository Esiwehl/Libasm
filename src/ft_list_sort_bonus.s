%define BEGIN_PTR   r14
%define CMP_FN      r12
%define CURRENT     rbx
%define NEXT        rdx
%define SWAPPED     r13

%macro CMP 3
    cmp %1, %2
    je %3
%endmacro

global ft_list_sort

section .text

ft_list_sort:
    CMP rdi, 0, .return
    CMP rsi, 0, .return

    push rbx
    push r12
    push r13
    push r14
    sub rsp, 8

    mov BEGIN_PTR, rdi
    mov CMP_FN, rsi

.pass:
    xor SWAPPED, SWAPPED
    mov CURRENT, [BEGIN_PTR]

.loopity:
    CMP CURRENT, 0, .end_pass

    mov NEXT, [CURRENT + 8]
    CMP NEXT, 0, .end_pass

    mov rdi, [CURRENT]
    mov rsi, [NEXT]
    call CMP_FN

    cmp eax, 0
    jle .gg_go_next

.swap:
    mov NEXT, [CURRENT + 8]

    mov r8, [CURRENT]
    mov r9, [NEXT]

    mov [CURRENT], r9
    mov [NEXT], r8

    mov SWAPPED, 1

.gg_go_next:
    mov CURRENT, [CURRENT + 8]
    jmp .loopity

.end_pass:
    CMP SWAPPED, 0, .done
    jmp .pass

.done:
    add rsp, 8
    pop r14
    pop r13
    pop r12
    pop rbx

.return:
    ret

%undef BEGIN_PTR
%undef CMP_FN
%undef CURRENT
%undef NEXT
%undef SWAPPED