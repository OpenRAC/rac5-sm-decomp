extern void func_01ED52F8(void);
extern int WaitSema(int semaphore);
extern int D_01EFEFE4;

int func_01ED5350(int operation)
{
    func_01ED52F8();
    WaitSema(D_01EFEFE4);
    return 0;
}
