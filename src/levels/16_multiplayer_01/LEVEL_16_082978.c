/* LEVEL_16:0x082978. Initializes the level record table once. */
extern signed char D_001A43C4;
extern void func_082888(void);

void func_082978(void)
{
    if (D_001A43C4 == 0) {
        func_082888();
        D_001A43C4 = 1;
    }
}
