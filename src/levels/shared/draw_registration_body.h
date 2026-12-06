    DrawQueues *layer_entry = &DRAW_QUEUES[layer];
    DrawCallback *node;

    if (layer_entry->free != 0) {
        DrawQueues *free_list = &DRAW_QUEUES[layer];
        int offset = slot * (int)sizeof(DrawCallback *) + layer * (int)sizeof(DrawQueues);
        DrawCallback **head = (DrawCallback **)((char *)&DRAW_QUEUES + sizeof(DrawCallback *) + offset);

        node = free_list->free;
        free_list->free = node->next;
        node->function = function;
        node->context = context;
        node->next = *head;
        *head = node;
    }
