/* USA FRONTEND.REL:0x010018, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 348/360 bytes, 75 differing words, first difference +0x8.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Verify the optional resource-word layout and the exact EE float-to-fixed conversion path, then reconcile the accepted callers and local bindings.
 * No matching credit.
 */
extern char *D_0002FE1C;
extern unsigned char D_0002FE01;
extern void func_00FAC0(unsigned int *record, int *x, int *y, int *z, int *w,
                        float frame);

int func_010018(unsigned int index, int *rect, float time)
{
    unsigned int *resource;
    unsigned int *table;
    unsigned int recordType;
    unsigned int hasExtraWord;
    float frame;

    if (index == 0xffffffffU)
        return 0;
    resource = (unsigned int *)D_0002FE1C;
    if (resource == 0)
        return 0;

    hasExtraWord = resource[1] & 1;
    D_0002FE01 = hasExtraWord;
    if ((resource[1] & 2) == 0)
        return 0;

    table = hasExtraWord ? resource + 5 : resource + 4;
    table += 1 + *table;
    if (hasExtraWord)
        ++table;
    if (index >= *table)
        return 0;

    table = (unsigned int *)table[1 + index];
    if (hasExtraWord)
        ++table;
    recordType = *table++;
    if ((recordType & 0x10000000U) == 0 || (recordType >> 29) != 2)
        return 0;

    if (time == 1.0f)
        frame = 2048.0f;
    else if (time == 0.0f)
        frame = 0.0f;
    else {
        int whole = (int)time;
        int fractional = (int)((time - (float)whole) * 2047.0f);
        frame = (float)(int)(((unsigned int)whole << 11) | (unsigned int)fractional);
    }

    func_00FAC0(table, rect, rect + 1, rect + 2, rect + 3, frame);
    return 1;
}
