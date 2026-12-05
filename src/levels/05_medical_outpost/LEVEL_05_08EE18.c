/* LEVEL_05:0x08EE18. Initializes the level record table once. */
extern signed char D_001E5714;
extern void func_08ED28(void);

void func_08EE18(void)
{
    if (D_001E5714 == 0) {
        func_08ED28();
        D_001E5714 = 1;
    }
}
