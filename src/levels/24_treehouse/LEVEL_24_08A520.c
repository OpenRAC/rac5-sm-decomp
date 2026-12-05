/* LEVEL_24:0x08A520. Initializes the level record table once. */
extern signed char D_001C7014;
extern void func_08A430(void);

void func_08A520(void)
{
    if (D_001C7014 == 0) {
        func_08A430();
        D_001C7014 = 1;
    }
}
