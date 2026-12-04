/* USA LEVEL_01.REL:0x01BA30, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 324/372 bytes, 84 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/20 placements.
 * Reopen: Reconcile the status ABI of 01B9B0 and 01B9D8 and their callers, then recover the retained table cursor and status-store ordering.
 * No matching credit.
 */
typedef struct {
    unsigned char disabled;
    unsigned char pad01[0xb];
    int stage;
    unsigned char pad10[0x30];
} Operation;

typedef struct {
    Operation *entries;
    unsigned int count;
} OperationList;

extern OperationList D_001F0EE0[];
extern int func_01B9B0(int list, Operation *entry);
extern int func_01B9D8(int list, Operation *entry);

int func_01BA30(int list)
{
    unsigned int i;
    unsigned int enabled;
    unsigned int finished;
    OperationList *operations;

    if ((unsigned int)list - 1U >= 10)
        return 0;

    operations = &D_001F0EE0[list];
    enabled = 0;
    finished = 0;
    for (i = 0; i < operations->count; ++i) {
        if (operations->entries[i].stage == 1 &&
            func_01B9B0(list, &operations->entries[i]))
            operations->entries[i].stage = 2;

        if (operations->entries[i].stage == 2 &&
            func_01B9D8(list, &operations->entries[i]))
            operations->entries[i].stage = 3;

        if (!operations->entries[i].disabled) {
            ++enabled;
            if (operations->entries[i].stage == 3)
                ++finished;
        }
    }
    return enabled == finished;
}
