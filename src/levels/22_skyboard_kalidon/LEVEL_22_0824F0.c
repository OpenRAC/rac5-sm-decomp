/* LEVEL_22:0x0824F0. Initializes the level record table once. */
extern signed char D_00155714;
extern void func_082400(void);

void func_0824F0(void)
{
    if (D_00155714 == 0) {
        func_082400();
        D_00155714 = 1;
    }
}
