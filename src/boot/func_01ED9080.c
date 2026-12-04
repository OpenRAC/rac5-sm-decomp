/*
 * LoadExecPS2 and Exit call this before their terminal system calls.
 * Both callers discard the status returned by InitTLB.
 * The sdk991111 route with -O2 -G0 reproduces all eight bytes in an isolated
 * USA boot link. The terminal transfer still requires promotion review.
 */
extern int InitTLB(void);

void func_01ED9080(void)
{
    InitTLB();
}
