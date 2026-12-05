/* LEVEL_19:0x082E28. Initializes the level record table once. */
extern signed char D_001A5544;
extern void func_082D38(void);

void func_082E28(void)
{
    if (D_001A5544 == 0) {
        func_082D38();
        D_001A5544 = 1;
    }
}
