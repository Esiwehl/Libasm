#include <stdio.h>
#include <limits.h>

int ft_atoi_base(char *str, char *base);

#define GREEN "\033[32m"
#define RED "\033[31m"
#define RESET "\033[0m"

void test(char *str, char *base, int expected)
{
    int got = ft_atoi_base(str, base);

    printf("%s\n", got == expected ? "\033[32mOK\033[0m" : "\033[31mKO\033[0m");
}

int main(void)
{
    test("123", "0123456789", 123);
    test("-7Fz", "0123456789ABCDEF", -127);
    test("+101", "01", 5);
    test("-101", "01", -5);
    test("ba", "ab", 2);
    test("a", "a", 0);
    test("a", "aab", 0);
    test("a", "ab+", 0);
    test("a", "ab ", 0);
    test("b", "ab", 1);
    test("----1", "01", 0);
    test("", "01", 0);
    test(NULL, "01", 0);
    test("10", NULL, 0);
    test("2147483647", "0123456789", INT_MAX);
    test("-2147483648", "0123456789", INT_MIN);

    return 0;
}