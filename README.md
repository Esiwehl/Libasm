# 42 Libasm 
A project that introduces assembly programming by recreating some standard C library functions in x86_64 assembly using NASM. Emphasis in this project is on understanding what is actually happening under the hood when we write programs in C.

## x86-64 System V ABI cheat sheet
- Function args #1–6: `rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9`. Integer/pointer return: `rax`.
- Caller-saved: `rax`, `rcx`, `rdx`, `rdi`, `rsi`, `r8`–`r11`; callbacks may overwrite them all.
- Callee-saved: `rbx`, `rbp`, `r12`–`r15`; push/pop to restore registers that you use. popping ideally happens in the reverse order in which you pushed.
- Before any **call** instruction, `rsp` must be divisible by 16. On function entry, `rsp % 16 == 8`.
- Linux **syscall** arguments #1–6: `rdi`, `rsi`, `rdx`, `r10`, `r8`, `r9`, with syscall number in `rax`; `syscall` clobbers `rcx` and `r11`.
- System V ELF64 position-independent external calls: `call malloc wrt ..plt`, `call free wrt ..plt`, `call __errno_location wrt ..plt`.
- `t_list` is two 8-byte pointers: `data` at offset `0`, `next` at offset `8`. <-- Not really an ABI thing, more a 42 thing..

## Mandatory functions
1. **`ft_strlen`**: counts bytes to NUL, *not* UTF-8 characters. Passing NULL or a pointer to an unterminated string is undefined, as with `strlen`.
2. **`ft_strcpy`**: copies the terminating NUL and returns the original destination pointer. Destination must be large enough; source/destination overlap is undefined. No size parameter exists, so no bounds checking is possible.
3. **`ft_strcmp`**: compares each byte as **unsigned** (`movzx`), returning a negative/zero/positive result. Using signed `char` for bytes >=128 gives incorrect ordering. Only the sign of a `strcmp` result is portable, not its exact magnitude.
4. **`ft_write`**: Linux syscall 1; a raw syscall returns `-errno` on error while the C function must return `-1` **and set thread-local `errno`**. Non-error short writes can happen, and `EINTR` can occur. The caller decides whether/how to retry. A write to a broken pipe may generate SIGPIPE.
5. **`ft_read`**: Linux syscall 0; identical error/`errno` conversion. EOF returns zero, not an error. Short reads are normal, `EINTR` is possible, and buffers do not gain a trailing `\0`. It is incorrect to convert every read result of less than `count` into a failure.
6. **`ft_strdup`**: allocates `strlen(s)+1` with libc `malloc` and copies bytes including NUL. Caller must `free()` the returned string. On allocation failure, returns NULL. The incoming source pointer is kept in callee-saved `rbx` because malloc may overwrite caller-saved registers. Passing NULL is undefined like normal `strdup`. Inputs so enormous that `strlen+1` overflows are outside meaningful ordina

## Bonus functions
7. **`ft_atoi_base`**: validates that the base contains 2+ different, non-NUL chars and no `+`, `-`, space, or ASCII `\t`–`\r`. Skips leading ASCII whitespace, accepts **one optional sign**, converts as many valid digits as possible, and stops at the first bad digit. `str=NULL` or `base=NULL` returns zero as a convenience. Integer overflow is not diagnosed: arithmetic wraps at 32 bits. The annex says "like ft_atoi"; if your school expects *multiple* signs (the separate Piscine-style `ft_atoi` rule), adapt the `.sign` branch. This implementation follows standard `atoi`'s single optional sign.
8. **`ft_list_push_front`**: mallocs exactly 16 bytes for a node, stores data and the prior head, then updates the head pointer. On malloc failure, it leaves the original list unchanged. The `data` pointer is **not** copied or freed here. A NULL `begin_list` is ignored as a defensive choice; the PDF does not require this special case.
9. **`ft_list_size`**: counts nodes until a NULL next pointer. It does not detect cycles; counting beyond `INT_MAX` cannot be represented by the specified return type.
10. **`ft_list_sort`**: stable bubble sort, swapping `data` pointers rather than relinking nodes. Uses `cmp(a,b) > 0` to decide to swap. Time: O(n²), space: O(1). Because data pointers are swapped, any external assumption that a node retains its original data after sorting is invalid. Comparator must accept the two `data` pointers, return a signed ordering result, and not mutate/free list nodes during comparison. NULL list/comparator is ignored as a defensive choice.
11. **`ft_list_remove_if`**: uses the pointer-to-pointer pattern (`link = &head`, then `link = &node->next`) so consecutive matches, head removal, and tail removal all work. When comparison is zero, unlinks first, then `free_fct(node->data)`, then `free(node)`. Data must be safe to release using `free_fct`; don't use a stack-allocated or static pointer with `free`. Ensure `data_ref` remains valid for the entire traversal even if removed nodes own equal data. A NULL list pointer or callback is ignored as a defensive choice.