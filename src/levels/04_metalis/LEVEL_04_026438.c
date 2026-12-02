typedef void (*MovieCompletion)(void *context);

/* LEVEL_04:0x026438 -- placement copy of LEVEL_01_0267A8.c: stores two globals, formats a status string into a fixed buffer using a byte derived from the first argument, then forwards all arguments to a second routine. */

extern int D_00234170;
extern int D_0020D058;
extern int D_0020D05C;
extern char D_0024A660[];
extern char D_00226458[];

int sprintf(char *buf, const char *fmt, ...);
void func_0263F8(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026438(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6)
{
    int t;

    t = D_00234170;
    D_0020D058 = a0;
    D_0020D05C = t;
    sprintf(D_0024A660, D_00226458, t, t, (signed char)(a0 + 0x41));
    func_0263F8(D_0024A660, a1, completion, secondary, context, a5, a6);
}
