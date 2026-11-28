void ft_list_sort(t_list **begin_list, int (*cmp)())
{
    if (!begin_list || !cmp)
        return;

    int swapped = 1;

    while (swapped)
    {
        swapped = 0;
        t_list *cur = *begin_list;

        while (cur && cur->next)
        {
            if ((*cmp)(cur->data, cur->next->data) > 0)
            {
                void *tmp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = tmp;
                swapped = 1;
            }
            cur = cur->next;
        }
    }
}