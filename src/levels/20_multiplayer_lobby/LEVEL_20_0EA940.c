/* USA LEVEL_20.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_118428.c
   (LEVEL_16.REL 0x118428), placed at 0x0EA940..+156. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_16:0x118428 -- counts down a shared timer, then runs two checks and two dispatches. */
extern int D_0011AB8C;
extern char *func_000D90(void);
extern int func_0E7EE0(void);
extern void *func_0E5858(int index);
extern void func_08EF78(int slot, int a, int b, int c, int d, int e);
extern char D_000EA9F0[];

void func_118428(void)
{
    unsigned int s0;
    int v;
    unsigned int d = 0xFFFFFFFF;

    if (D_0011AB8C != 0) {
        D_0011AB8C = D_0011AB8C - 1;
        return;
    }
    if (func_000D90() == 0) {
        return;
    }
    if (func_0E7EE0() != 0) {
        return;
    }
    for (s0 = 0; s0 < 2; s0++) {
        v = (int)(unsigned int)func_0E5858(s0);
        func_08EF78(s0, (int)D_000EA9F0, v, d, 3, 0x1D6);
    }
}
