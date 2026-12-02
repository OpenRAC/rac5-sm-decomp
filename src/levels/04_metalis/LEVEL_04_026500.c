typedef void (*MovieCompletion)(void *context);

/* LEVEL_04:0x026500 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_0020D05C;
extern unsigned int D_0020D058;
extern char D_0024A660[];
extern char D_00226458[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0263F8(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026500(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_0020D058 = a1;
    D_0020D05C = a0;
    sprintf(D_0024A660, D_00226458, a0, a0, (char)(a1 + 0x41));
    func_0263F8(D_0024A660, a2, completion, secondary, context, t2, t3);
}
