typedef void (*MovieCompletion)(void *context);

/* LEVEL_07:0x026D70 -- placement copy of LEVEL_01_0267A8.c: stores two globals, formats a status string into a fixed buffer using a byte derived from the first argument, then forwards all arguments to a second routine. */

extern int D_0022F4F0;
extern int D_002081D8;
extern int D_002081DC;
extern char D_00245760[];
extern char D_002217D8[];

int sprintf(char *buf, const char *fmt, ...);
void func_026D30(char *, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026D70(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6)
{
    int t;

    t = D_0022F4F0;
    D_002081D8 = a0;
    D_002081DC = t;
    sprintf(D_00245760, D_002217D8, t, t, (signed char)(a0 + 0x41));
    func_026D30(D_00245760, a1, completion, secondary, context, a5, a6);
}
