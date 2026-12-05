/* LEVEL_03:0x091350. Initializes the level record table once. */
extern signed char D_0020EA14;
extern void func_091260(void);

void func_091350(void)
{
    if (D_0020EA14 == 0) {
        func_091260();
        D_0020EA14 = 1;
    }
}
