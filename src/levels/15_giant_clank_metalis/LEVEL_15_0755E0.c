/* LEVEL_15:0x0755E0. Initializes the level record table once. */
extern signed char D_0014B014;
extern void func_0754F0(void);

void func_0755E0(void)
{
    if (D_0014B014 == 0) {
        func_0754F0();
        D_0014B014 = 1;
    }
}
