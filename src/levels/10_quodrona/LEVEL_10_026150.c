typedef void (*MovieCompletion)(void *context);

/* LEVEL_10:0x026150 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_001FCEDC;
extern unsigned int D_001FCED8;
extern char D_00239260[];
extern char D_00215A58[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_026048(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026150(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_001FCED8 = a1;
    D_001FCEDC = a0;
    sprintf(D_00239260, D_00215A58, a0, a0, (char)(a1 + 0x41));
    func_026048(D_00239260, a2, completion, secondary, context, t2, t3);
}
