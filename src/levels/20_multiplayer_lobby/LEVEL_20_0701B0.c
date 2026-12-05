/* LEVEL_20:0x0701B0. Initializes the level record table once. */
extern signed char D_00106AA4;
extern void func_0700C0(void);

void func_0701B0(void)
{
    if (D_00106AA4 == 0) {
        func_0700C0();
        D_00106AA4 = 1;
    }
}
