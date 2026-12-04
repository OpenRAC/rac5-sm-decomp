typedef void (*MovieCompletion)(void *context);

/* LEVEL_19:0x023F48 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_001A2B64;
extern unsigned int D_001A2B60;
extern char D_001DECE0[];
extern char D_001C2CB8[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_023F08(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_023F48(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_001A2B60 = a1;
    D_001A2B64 = a0;
    sprintf(D_001DECE0, D_001C2CB8, a0, a0, (char)(a1 + 0x41));
    func_023F08(D_001DECE0, a2, completion, secondary, context, t2, t3);
}
