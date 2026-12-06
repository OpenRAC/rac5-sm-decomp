/* LEVEL_02:0x097DF0. Initializes the level record table once. */
extern signed char D_0020B354;
extern void func_097D00(void);

void func_097DF0(void)
{
    if (D_0020B354 == 0) {
        func_097D00();
        D_0020B354 = 1;
    }
}
