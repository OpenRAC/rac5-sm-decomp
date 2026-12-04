/* USA LEVEL_01.REL 0x023838, 636-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 616 bytes with 133 differing words,
 * first difference +0xC in LEVEL_01.
 * Resolve the mode/selector contract and represent the independently evidenced
 * single-player and multiplayer thresholds in the placement policy before
 * retrying common source.
 */
extern unsigned int func_024C18(unsigned int, int);
extern int func_024B08(int, int, unsigned int, int);
extern int func_024C98(int, int, int);
extern int func_024EA0(int, int);
extern int func_0252D8(int, int);

void func_023838(unsigned short *flags, int category, int selector, long mode)
{
    int state, slot, available;

    if (category == 2) {
        state = func_024C98(2, 1, selector);
        if ((unsigned char)state == 1)
            *flags |= 2;
        else
            *flags &= ~2;
        if (state == 0)
            *flags |= 4;
        else
            *flags &= ~4;
        *flags |= 8;
    } else if (category == 5) {
        available = func_024C98(5, 11, -1);
        if (mode == -1)
            mode = func_0252D8(5, -1);
        if (available || mode != 0)
            *flags &= ~2;
        else
            *flags |= 2;
    } else {
        if (mode == -1)
            state = func_024EA0(category, selector);
        else
            state = mode >= 3;

        if ((unsigned char)state == 1)
            *flags |= 1;
        else
            *flags &= ~1;
        if (state == 0)
            *flags |= 2;
        else
            *flags &= ~2;

        slot = func_024C18(category, 0);
        if (func_024B08(category, slot, 0, selector)) {
            available = func_024C98(category, slot, selector);
            if (((state ^ 1) & 1) && available)
                *flags |= 4;
            else
                *flags &= ~4;
            if (state && available)
                *flags |= 8;
            else
                *flags &= ~8;
        }
        slot = func_024C18(category, 1);
        if (func_024B08(category, slot, 1, selector)) {
            available = func_024C98(category, slot, selector);
            if (((state ^ 1) & 1) && available)
                *flags |= 0x10;
            else
                *flags &= ~0x10;
            if (state && available)
                *flags |= 0x20;
            else
                *flags &= ~0x20;
        }
    }
}
