/* Forward the runtime exit status to the boot kernel. */
extern void Exit(int status);

void _exit(int status)
{
    Exit(status);
}
