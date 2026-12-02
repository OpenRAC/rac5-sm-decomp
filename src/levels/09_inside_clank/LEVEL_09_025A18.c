typedef void (*MovieCompletion)(void *context);

/* LEVEL_09:0x025A18 -- placement copy of LEVEL_01_0267A8.c: stores two globals, formats a status string into a fixed buffer using a byte derived from the first argument, then forwards all arguments to a second routine. */

extern int D_002043F0;
extern int D_001DDCD8;
extern int D_001DDCDC;
extern char D_002175E0[];
extern char D_001F66D8[];

int sprintf(char *buf, const char *fmt, ...);
void func_0259D8(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_025A18(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6)
{
    int t;

    t = D_002043F0;
    D_001DDCD8 = a0;
    D_001DDCDC = t;
    sprintf(D_002175E0, D_001F66D8, t, t, (signed char)(a0 + 0x41));
    func_0259D8(D_002175E0, a1, completion, secondary, context, a5, a6);
}
