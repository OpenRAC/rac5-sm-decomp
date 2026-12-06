    PoolLayout *layout = owner->layout;
    PoolHeader *header = block->header;
    int count = block->count - 1;
    int stride = layout->stride;
    int first_offset = layout->first_offset;
    unsigned char *first = (unsigned char *)header + first_offset;
    unsigned char *last = first + stride * count;
    unsigned char *node = first;

    while (node != last) {
        unsigned char *next = node + stride;
        *(unsigned char **)(node + FREE_LIST_LINK_OFFSET) = next;
        node = next;
    }
    *(unsigned char **)(node + FREE_LIST_LINK_OFFSET) = 0;
    header->head = first;
    header->used = 0;
