/* USA LEVEL_01.REL:0x195760, 308-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0. Linked 276 bytes,
 * 67 differing words, first at +0x0. No matching credit.
 * The caller consumes the return values forwarded by 1D5D98 and 1D4450.
 * Reopen after reviewing those wrapper contracts and the globals live through successive calls.
 */

extern unsigned int D_00297DC0[];

extern unsigned int D_00208794;
extern unsigned int D_0020878C;
extern int D_00208790;
extern int D_00208788;
extern int D_00208798;
extern int D_0020879C;
extern int D_00208784;
extern int D_002087A0;

/*
 * Both wrappers forward the result of their final call. The caller stores both
 * values as handles.
 */
extern int func_1D5D98(int slot, unsigned int key, int a, int b, int c, int d);
extern int func_1D4450(unsigned int key);
extern int func_1D44B0(unsigned int key);
extern int func_12A068(unsigned int key);

void func_195760(void)
{
    unsigned int *settings = D_00297DC0;

    D_00208794 = (D_00208794 & 0xF800FFFFu) | (settings[0xBC / 4] << 16);
    D_0020878C = (D_0020878C & 0xF800FFFFu) | (settings[0x94 / 4] << 16);

    D_00208790 = func_1D5D98(11, settings[0x34 / 4], 0, 0, 1, 1);
    D_00208788 = func_1D4450((settings[0x13C / 4] << 16) | 0x80005041u);
    D_00208798 = func_1D44B0((settings[0x134 / 4] << 16) | 0x80005041u);
    D_0020879C = func_1D44B0((settings[0x138 / 4] << 16) | 0x80005041u);
    D_00208784 = func_1D44B0((settings[0x130 / 4] << 16) | 0x80003044u);
    D_002087A0 = func_12A068(0x71EE0217u);
}
