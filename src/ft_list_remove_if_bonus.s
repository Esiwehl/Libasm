%define BEGIN_PTR   r12
%define DATA_REF    r13
%define CMP_FN      r14
%define FREE_FN     r15

%macro CMP 3
    cmp %1, %2
    je %3
%endmacro

global ft_list_remove_if
extern free


section .text
ft_list_remove_if:
    CMP rdi, 0, .return
    CMP rdx, 0, .return
    CMP rcx, 0, .return

    push rbx
    push r12
    push r13
    push r14
    push r15

    mov BEGIN_PTR, rdi
    mov DATA_REF, rsi
    mov CMP_FN, rdx
    mov FREE_FN, rcx

.loopity:
    mov rbx, [BEGIN_PTR]
    CMP rbx, 0, .done 

    mov rdi, [rbx]
    mov rsi, DATA_REF
    call CMP_FN

    CMP rax, 0, .unlink
    jmp .gg_go_next

.unlink:
    mov rax, [rbx + 8]
    mov [BEGIN_PTR], rax
    mov rdi, [rbx]
    call FREE_FN
    mov rdi, rbx
    call free wrt ..plt
    jmp .loopity  
    

.gg_go_next:
    lea BEGIN_PTR, [rbx + 8]
    jmp .loopity

.done:
    pop    r15
    pop    r14
    pop    r13
    pop    r12
    pop    rbx

.return:
    ret

%undef BEGIN_PTR
%undef DATA_REF
%undef CMP_FN
%undef FREE_FN