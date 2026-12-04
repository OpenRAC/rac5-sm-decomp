/* LEVEL_05:0x15FA68 -- placement copy of LEVEL_02_180558.c: calls a helper with a child's field; when it succeeds, marks the record and returns 1. */
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);

int func_15FA68(char *record, void *point)
{
    int value = func_082088((const struct TriggerVolume *)(*(void **)(*(char **)(record + 0x54) + 8)), point);

    if (value != 0) {
        record[0x45] = 2;
        return 1;
    }
    return 0;
}
