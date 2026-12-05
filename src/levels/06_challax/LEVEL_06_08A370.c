/* LEVEL_06:0x08A370. Initializes the level record table once. */
extern signed char D_001E5294;
extern void func_08A280(void);

void func_08A370(void)
{
    if (D_001E5294 == 0) {
        func_08A280();
        D_001E5294 = 1;
    }
}
