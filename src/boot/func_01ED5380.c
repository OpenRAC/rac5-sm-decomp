/* Release the file I/O lock. */
extern int D_01EFEFE4;
extern int SignalSema(int semaphore);

void func_01ED5380(void)
{
    SignalSema(D_01EFEFE4);
}
