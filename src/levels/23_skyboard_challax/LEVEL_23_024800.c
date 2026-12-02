typedef void (*MovieCompletion)(void *context);

/* LEVEL_23:0x024800 -- placement copy of LEVEL_01_0267A8.c: stores two globals, formats a status string into a fixed buffer using a byte derived from the first argument, then forwards all arguments to a second routine. */

extern int D_001ED970;
extern int D_001C72D8;
extern int D_001C72DC;
extern char D_001FD2E0[];
extern char D_001DFC58[];

int sprintf(char *buf, const char *fmt, ...);
void func_0247C0(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_024800(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6)
{
    int t;

    t = D_001ED970;
    D_001C72D8 = a0;
    D_001C72DC = t;
    sprintf(D_001FD2E0, D_001DFC58, t, t, (signed char)(a0 + 0x41));
    func_0247C0(D_001FD2E0, a1, completion, secondary, context, a5, a6);
}
