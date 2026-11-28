#include <stdlib.h>
#include <stdio.h>
#include "libasm.h"

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

static int passed = 0;
static int failed = 0;

#define TEST(expr) do {                                  \
    if (expr) {                                          \
        printf(GREEN "OK" RESET "  %s\n", #expr);        \
        passed++;                                        \
    } else {                                             \
        printf(RED "KO" RESET "  %s\n", #expr);          \
        failed++;                                        \
    }                                                    \
} while (0)


#define TEST_NUM(expr, expected) do {                    \
    long got = (expr);                                   \
    long want = (expected);                              \
    if (got == want) {                                   \
        printf(GREEN "OK" RESET "  %s (%ld)\n",          \
            #expr, got);                                 \
        passed++;                                        \
    } else {                                             \
        printf(RED "KO" RESET                            \
            "  %s (got %ld, expected %ld)\n",            \
            #expr, got, want);                           \
        failed++;                                        \
    }                                                    \
} while (0)

static int cmp_int(void *a, void *b)
{
    int x = *(int *)a;
    int y = *(int *)b;
    return (x > y) - (x < y);
}

static int free_calls;

static void free_counted(void *p)
{
    free_calls++;
    free(p);
}

static void push_int(t_list **head, int n)
{
    int *p = malloc(sizeof(int));
    if (!p)
    {
        printf(RED "KO" RESET "  malloc failed\n");
        exit(1);
    }
    *p = n;
    ft_list_push_front(head, p);
    if (!*head)
    {
        printf(RED "KO" RESET "  ft_list_push_front failed\n");
        free(p);
        exit(1);
    }
}
static void test_lists(void)
{
    printf("\n========== LISTS ==========\n");

    t_list *head = NULL;

    TEST_NUM(ft_list_size(head), 0);

    ft_list_push_front(&head, NULL);
    TEST(head != NULL);

    if (head)
    {
        TEST(head->data == NULL);
        TEST(head->next == NULL);
        free(head);
        head = NULL;
    }

    int vals[] = {3, 1, 2, 1, 4, -5, 5};

    for (size_t i = 0; i < 7; i++)
        push_int(&head, vals[i]);

    TEST_NUM(ft_list_size(head), 7);

    ft_list_sort(&head, cmp_int);

    int expected[] = {-5, 1, 1, 2, 3, 4, 5};
    t_list *it = head;

    for (size_t i = 0; i < 7; i++)
    {
        if (!it || !it->data)
        {
            TEST(0);
            break;
        }
        TEST_NUM(*(int *)it->data, expected[i]);
        it = it->next;
    }
    TEST(it == NULL);

    int ref = 1;
    free_calls = 0;

    ft_list_remove_if(&head, &ref, cmp_int, free_counted);
    TEST_NUM(free_calls, 2);
    TEST_NUM(ft_list_size(head), 5);

    ft_list_remove_if(&head, &ref, cmp_int, free_counted);
    TEST_NUM(free_calls, 2);

    int all[] = {-5, 2, 3, 4, 5};

    for (size_t i = 0; i < 5; i++)
    {
        if (!head || !head->data)
        {
            TEST(0);
            break;
        }

        TEST_NUM(*(int *)head->data, all[i]);

        t_list *next = head->next;
        free(head->data);
        free(head);
        head = next;
    }

    TEST(head == NULL);

    while (head)
    {
        t_list *next = head->next;
        free(head->data);
        free(head);
        head = next;
    }

    ft_list_sort(&head, cmp_int);
    ft_list_remove_if(&head, &ref, cmp_int, free_counted);
    TEST_NUM(ft_list_size(head), 0);

    printf("\n========== REMOVE IF ==========\n");

    push_int(&head, 8);
    push_int(&head, 8);
    push_int(&head, 9);
    push_int(&head, 8);
    push_int(&head, 8);

    int eight = 8;
    free_calls = 0;

    ft_list_remove_if(&head, &eight, cmp_int, free_counted);

    TEST_NUM(free_calls, 4);
    TEST(head != NULL);

    if (head)
    {
        TEST(head->next == NULL);
        if (head->data)
            TEST_NUM(*(int *)head->data, 9);
        else
            TEST(0);
    }

    int nine = 9;
    ft_list_remove_if(&head, &nine, cmp_int, free_counted);

    TEST_NUM(free_calls, 5);
    TEST(head == NULL);

    while (head)
    {
        t_list *next = head->next;
        free(head->data);
        free(head);
        head = next;
    }
}

int main(void)
{
    test_lists();

    printf("\n========== RESULTS ==========\n");
    printf(GREEN "Passed: %d\n" RESET, passed);
    printf(RED "Failed: %d\n" RESET, failed);

    if (failed == 0)
        printf(GREEN "All tests passed!\n" RESET);
    else
        printf(RED "Some tests failed!\n" RESET);

    return (failed != 0);
}