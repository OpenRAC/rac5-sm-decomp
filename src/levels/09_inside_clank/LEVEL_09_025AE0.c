typedef void (*MovieCompletion)(void *context);

/* LEVEL_09:0x025AE0 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_001DDCDC;
extern unsigned int D_001DDCD8;
extern char D_002175E0[];
extern char D_001F66D8[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0259D8(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_025AE0(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_001DDCD8 = a1;
    D_001DDCDC = a0;
    sprintf(D_002175E0, D_001F66D8, a0, a0, (char)(a1 + 0x41));
    func_0259D8(D_002175E0, a2, completion, secondary, context, t2, t3);
}
