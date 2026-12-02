/* LEVEL_02:0x180558 -- calls a helper with a child's field; when it succeeds, marks the record and returns 1. */
extern int func_08B060(void *volume, const float *point);

int func_180558(char *record, void *v)
{
    int value = func_08B060(*(void **)(*(char **)(record + 0x54) + 8), v);

    if (value != 0) {
        record[0x45] = 2;
        return 1;
    }
    return 0;
}
