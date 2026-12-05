/* LEVEL_10:0x091A90. Initializes the level record table once. */
extern signed char D_001FF394;
extern void func_0919A0(void);

void func_091A90(void)
{
    if (D_001FF394 == 0) {
        func_0919A0();
        D_001FF394 = 1;
    }
}
