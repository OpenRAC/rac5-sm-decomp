typedef void (*MovieCompletion)(void *context);

/* LEVEL_20:0x020FB0 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_001040C4;
extern unsigned int D_001040C0;
extern char D_001364E0[];
extern char D_00122B38[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_020F70(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_020FB0(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_001040C0 = a1;
    D_001040C4 = a0;
    sprintf(D_001364E0, D_00122B38, a0, a0, (char)(a1 + 0x41));
    func_020F70(D_001364E0, a2, completion, secondary, context, t2, t3);
}
