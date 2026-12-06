    const SortEntry *a = left;
    const SortEntry *b = right;

    if (a->key < b->key)
        return -1;
    if (b->key < a->key)
        return 1;
    return 0;
