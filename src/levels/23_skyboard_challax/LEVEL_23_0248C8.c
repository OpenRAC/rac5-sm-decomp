typedef void (*MovieCompletion)(void *context);

/* LEVEL_23:0x0248C8 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_001C72DC;
extern unsigned int D_001C72D8;
extern char D_001FD2E0[];
extern char D_001DFC58[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0247C0(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_0248C8(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_001C72D8 = a1;
    D_001C72DC = a0;
    sprintf(D_001FD2E0, D_001DFC58, a0, a0, (char)(a1 + 0x41));
    func_0247C0(D_001FD2E0, a2, completion, secondary, context, t2, t3);
}
