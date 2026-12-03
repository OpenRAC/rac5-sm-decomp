/* Restore the kernel memory translation state and pass on the exit status. */
extern void func_01ED9080(void);
extern void _Exit(int status);

void Exit(int status)
{
    func_01ED9080();
    _Exit(status);
}
