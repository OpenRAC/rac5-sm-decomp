/* RAC5 role
 * Symbol: func_18ADD8
 * Name: InitLinkedObjectTint
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: high
 * Behavior: Requires a nonzero level offset, sets a dark gray tint and starts a
 *   62.5-frame timer in state zero. Returns zero if the offset is missing.
 * Evidence: The three color channels are all 79. The indexed model block also receives
 *   flag 0x40.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x18C2B8
 */
extern int D_0021F414;

static __inline__ int Rebase(int *slot)
{
    int v;

    v = *slot;
    if (v == 0) {
        return 0;
    }
    *slot = D_0021F414 + v;
    return 1;
}

int func_18ADD8(char *object)
{
    int *info;
    char *table;
    int *entry;
    int *block;

    info = *(int **)(object + 0x54);
    if (!Rebase(info + 1)) {
        return 0;
    }
    *(unsigned int *)(object + 0x68) = 0xFF4F4F4FU;
    *(float *)(object + 0x70) = 62.5f;
    *(unsigned char *)(object + 0x77) = 0x32;
    *(unsigned char *)(object + 0x76) = 0x32;
    *(unsigned int *)(object + 0x64) |= 0x800040U;
    table = *(char **)(*(char **)(object + 0x40) + 4);
    entry = *(int **)(table + *(unsigned char *)(object + 0x44) * 0x34 + 4);
    block = (int *)entry[3];
    *(unsigned int *)((char *)block + 0x68) |= 0x40;
    *(unsigned char *)(object + 0x45) = 0;
    return 1;
}
