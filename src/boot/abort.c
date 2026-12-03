/* End the program with the failure status. */
extern void _exit(int status) __attribute__((noreturn));

void abort(void)
{
    _exit(1);
}
