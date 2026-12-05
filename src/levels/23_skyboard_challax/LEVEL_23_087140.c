/* LEVEL_23:0x087140. Initializes the level record table once. */
extern signed char D_001C9794;
extern void func_087050(void);

void func_087140(void)
{
    if (D_001C9794 == 0) {
        func_087050();
        D_001C9794 = 1;
    }
}
