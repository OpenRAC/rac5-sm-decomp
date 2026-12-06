/* Start the kernel timer and restore the caller's interrupt state. */
extern int DIntr(void);
extern int EIntr(void);
extern void SetT2_MODE(unsigned int value);
extern unsigned long long iGetTimerSystemTime(void);
extern void func_01ED94D8(unsigned long long time);

int StartTimerSystemTime(void)
{
    int enabled = DIntr();
    unsigned int mode = *(volatile unsigned int *)0x10001010;
    if (mode & 0x80) {
        if (enabled)
            EIntr();
        return 1;
    }

    SetT2_MODE((mode & ~0xC00u) | 0x80);
    func_01ED94D8(iGetTimerSystemTime());
    if (enabled)
        EIntr();
    return 0;
}
