typedef struct {
    unsigned int fields[2];
    unsigned int key;
} RankedEntry;

typedef struct {
    RankedEntry **entries;
    unsigned int count;
} EntryList;

/* Move entries beaten by a subsequent key, then compact the remaining list. */
void func_01E99560(EntryList *remaining, EntryList *moved)
{
    unsigned int count = remaining->count;
    unsigned int previous[count];
    unsigned int top = (unsigned int)-1;
    unsigned int i;
    unsigned int kept = 0;

    for (i = 0; i < count; ++i) {
        while (top != (unsigned int)-1 &&
               (int)(remaining->entries[i]->key - remaining->entries[top]->key) < 0) {
            unsigned int popped = top;
            top = previous[popped];
            moved->entries[moved->count] = remaining->entries[popped];
            ++moved->count;
            remaining->entries[popped] = 0;
        }
        previous[i] = top;
        top = i;
    }

    for (i = 0; i < count; ++i) {
        RankedEntry *entry = remaining->entries[i];
        if (entry != 0)
            remaining->entries[kept++] = entry;
    }
    remaining->count = kept;
}
