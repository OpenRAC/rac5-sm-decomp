/*
 * USA LEVEL_01.REL:0x0B3C68.
 * The signed index selects a byte relative to the level state base.
 * The neighboring setter uses the same byte address.
 * A zero byte stays unchanged. A nonzero byte is cleared.
 * The return value reports whether the byte changed.
 */
extern unsigned char *D_001F3FAC;

int func_0B3C68(int index)
{
    unsigned char *start = D_001F3FAC + 0x1960;
    unsigned char *cell = start - index;

    if (*cell == 0)
        return 0;
    *cell = 0;
    return 1;
}
