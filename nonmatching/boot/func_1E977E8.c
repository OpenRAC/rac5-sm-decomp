/* USA SCUS_976.15 boot copy_reg, 0x01E977E8..0x01E97864.
 * Adapted from the accepted LEVEL_01_1EBBD0.c with the measured boot call targets.
 */
extern void *func_1E97760(int, void *, int);
extern void *func_1EC614C(void *, const void *, unsigned int);

void *func_1E977E8(int mode, void *first, void *second)
{
    void *source = func_1E97760(mode, first, 0);
    void *target = func_1E97760(mode, second, 0);
    int length;
    if (mode >= 31) {
        if (mode < 64) length = 4;
        else length = 8;
    } else length = 16;
    return func_1EC614C(target, source, length);
}
