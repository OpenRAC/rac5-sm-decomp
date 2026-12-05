/* LEVEL_01:0x091720. Runs the particle table initialization once.
 * The earlier retained attempt adapted src/boot/PART_Init__Fv.c.
 */
extern signed char D_001F6394;
extern void func_091630(void);

void func_091720(void)
{
    if (D_001F6394 == 0) {
        func_091630();
        D_001F6394 = 1;
    }
}
