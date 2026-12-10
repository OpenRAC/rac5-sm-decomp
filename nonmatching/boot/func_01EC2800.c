extern int D_01EFC724;
extern int D_01EFC748;
extern int DIntr(void);
extern int EIntr(void);
extern void func_01EC27A8(void *packet, void *arg);
extern unsigned int sceSifAddCmdHandler(unsigned int id, void *handler, void *data);

int func_01EC2800(void)
{
    int interrupts_enabled;

    D_01EFC724 = 1;
    interrupts_enabled = DIntr();
    sceSifAddCmdHandler(0x80000012u, (void *)func_01EC27A8, 0);
    if (interrupts_enabled)
        EIntr();
    D_01EFC724 = 0;
    D_01EFC748 = 1;
    return 1;
}
