#include <stdio.h>
#include <string.h>
int ft_atoi_base(char *str, char *base);

int main(int argc, char **argv)
{
    printf("%d\n", argc);
    if (argc !=3) return 1;
    printf("%s from base %ld to base 10 is: %d\n", argv[1], strlen(argv[2]), ft_atoi_base(argv[1], argv[2]));

    return 0;
}