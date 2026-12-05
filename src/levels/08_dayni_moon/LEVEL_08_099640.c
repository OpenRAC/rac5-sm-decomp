/* LEVEL_08:0x099640. Initializes the level record table once. */
extern signed char D_0023F254;
extern void func_099550(void);

void func_099640(void)
{
    if (D_0023F254 == 0) {
        func_099550();
        D_0023F254 = 1;
    }
}
