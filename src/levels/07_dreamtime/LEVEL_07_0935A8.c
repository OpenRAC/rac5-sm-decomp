/* LEVEL_07:0x0935A8. Initializes the level record table once. */
extern signed char D_0020A694;
extern void func_0934B8(void);

void func_0935A8(void)
{
    if (D_0020A694 == 0) {
        func_0934B8();
        D_0020A694 = 1;
    }
}
