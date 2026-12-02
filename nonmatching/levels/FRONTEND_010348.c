/* USA FRONTEND.REL:0x010348, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 284/292 bytes, 70 differing words, first difference +0x8.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover table cursor and draw-loop register lifetimes with read and call ordering intact. Resolve the three local data symbols and draw helper per module.
 * No matching credit.
 */
extern char *D_0002FE1C;
extern unsigned char D_0002FE01;
extern unsigned int D_0002B1C8;
extern void func_010CA0(void *entry, int x, int y, int flags, int drawState,
                        float scaleX, float scaleY, float offset, float alpha);

void func_010348(unsigned int index, int drawState, float alpha)
{
    unsigned int *resource = (unsigned int *)D_0002FE1C;
    unsigned int *table;
    unsigned int count;
    unsigned int i;
    unsigned int hasExtraWord;
    unsigned int chosen;

    if (resource == 0)
        return;
    hasExtraWord = resource[1] & 1;
    chosen = D_0002B1C8;
    D_0002FE01 = hasExtraWord;
    if (chosen == 0xffffffffU)
        chosen = index;
    if ((resource[1] & 2) == 0)
        return;
    table = hasExtraWord ? resource + 5 : resource + 4;
    if (chosen >= *table)
        return;

    table = (unsigned int *)table[chosen + 1];
    if (hasExtraWord) {
        ++table;
        table += 1 + *table;
        ++table;
    }
    count = *table++;
    for (i = 0; i < count; ++i)
        func_010CA0((void *)table[i], 0, 0, 0, drawState, 1.0f, 1.0f, 0.0f, alpha);
}
