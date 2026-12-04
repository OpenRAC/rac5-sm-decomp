/* Default handler for C++ termination. */
extern void abort(void) __attribute__((noreturn));

void __default_terminate(void)
{
    abort();
}
