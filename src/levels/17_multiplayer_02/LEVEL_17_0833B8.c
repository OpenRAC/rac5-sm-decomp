/* LEVEL_17:0x0833B8. Initializes the level record table once. */
extern signed char D_001979C4;
extern void func_0832C8(void);

void func_0833B8(void)
{
    if (D_001979C4 == 0) {
        func_0832C8();
        D_001979C4 = 1;
    }
}
