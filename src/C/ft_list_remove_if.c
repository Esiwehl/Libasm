void ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)(), void (*free_fct)(void *))
{
    if (!begin_list || !cmp || !free_fct) return;

    for (t_list **node = **begin_list; *node != NULL;){
        t_list *tmp = *node;
        if ((*cmp)(tmp->data, data_ref) == 0)
        {
            *node = tmp->next;
            (*free_fct)(tmp->data);
            free(tmp);
            tmp = NULL;
        }
        else 
            node = &(tmp->next);
    }
}