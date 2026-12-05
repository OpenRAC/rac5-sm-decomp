/* LEVEL_18:0x0822C0. Initializes the level record table once. */
extern signed char D_001A5844;
extern void func_0821D0(void);

void func_0822C0(void)
{
    if (D_001A5844 == 0) {
        func_0821D0();
        D_001A5844 = 1;
    }
}
