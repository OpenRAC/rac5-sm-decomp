/* LEVEL_21:0x017C18 -- copy of the LEVEL_01_01BA30.c source, with this module's local names: advance the entries of one of ten lists through stages 1 to 3 and report whether every enabled entry has finished. */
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

extern OperationList D_00145B60[];
extern int func_017B98(int list, Operation *entry);
extern int func_017BC0(int list, Operation *entry);

int func_01BA30(int list)
{
    unsigned int i;
    unsigned int enabled;
    unsigned int finished;

    if ((unsigned int)list - 1U >= 10)
        return 0;

    enabled = 0;
    finished = 0;
    for (i = 0; i < D_00145B60[list].count; ++i) {
        if (D_00145B60[list].entries[i].stage == 1 &&
            func_017B98(list, &D_00145B60[list].entries[i]))
            D_00145B60[list].entries[i].stage = 2;

        if (D_00145B60[list].entries[i].stage == 2 &&
            func_017BC0(list, &D_00145B60[list].entries[i]))
            D_00145B60[list].entries[i].stage = 3;

        if (!D_00145B60[list].entries[i].disabled) {
            ++enabled;
            if (D_00145B60[list].entries[i].stage == 3)
                ++finished;
        }
    }
    return enabled == finished;
}
