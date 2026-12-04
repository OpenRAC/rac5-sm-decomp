typedef void (*MovieCompletion)(void *context);

/* LEVEL_03:0x026750 -- placement copy of LEVEL_01_026870.c. */
/* LEVEL_01:0x26870 -- records two state words, formats a label into a shared buffer and forwards the remaining arguments to a local dispatcher. */

extern unsigned int D_0020C55C;
extern unsigned int D_0020C558;
extern char D_0024ACE0[];
extern char D_002259D8[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_026648(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026750(int a0, int a1, int a2, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int t2, int t3)
{
    D_0020C558 = a1;
    D_0020C55C = a0;
    sprintf(D_0024ACE0, D_002259D8, a0, a0, (char)(a1 + 0x41));
    func_026648(D_0024ACE0, a2, completion, secondary, context, t2, t3);
}
