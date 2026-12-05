/* LEVEL_04:0x094818. Initializes the level record table once. */
extern signed char D_0020F854;
extern void func_094728(void);

void func_094818(void)
{
    if (D_0020F854 == 0) {
        func_094728();
        D_0020F854 = 1;
    }
}
