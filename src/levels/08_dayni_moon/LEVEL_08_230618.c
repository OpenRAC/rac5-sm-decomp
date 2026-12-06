typedef struct {
    unsigned int key;
    unsigned int value;
} SortEntry;

int func_230618(const void *left, const void *right)
{
    const SortEntry *a = left;
    const SortEntry *b = right;

    return (int)(b->key - a->key);
}
