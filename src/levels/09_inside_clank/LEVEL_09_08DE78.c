/* LEVEL_09:0x08DE78. Initializes the level record table once. */
extern signed char D_001E0194;
extern void func_08DD88(void);

void func_08DE78(void)
{
    if (D_001E0194 == 0) {
        func_08DD88();
        D_001E0194 = 1;
    }
}
