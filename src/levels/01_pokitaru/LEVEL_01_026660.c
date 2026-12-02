typedef void (*MovieCompletion)(void *context);

/* LEVEL_01:0x026660 -- queues a load request when none is pending: copies the name into the request buffer, stores the six request parameters and clears two result bytes. */
extern char *strncpy(char *dst, const char *src, unsigned int n);

extern unsigned char D_001F3ED0;
extern unsigned char D_001F3ED1;
extern unsigned char D_001F3ED2;
extern unsigned char D_001F3ED3;
extern unsigned char D_001F3ED4;
extern unsigned char D_001F3ED5;
extern unsigned char D_001F3EE5;
extern int D_001F3EEC;
extern MovieCompletion D_001F3F68;
extern MovieCompletion D_001F3F6C;
extern void *D_001F3F70;
extern char D_0022FE60[];

void func_026660(char *name, int a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    if (D_001F3ED0 == 0 && D_001F3ED1 == 0) {
        if (name != D_0022FE60) {
            strncpy(D_0022FE60, name, 0x5F);
            D_0022FE60[0x5F] = 0;
        }
        D_001F3ED3 = 0;
        D_001F3ED2 = a;
        D_001F3F68 = completion;
        D_001F3F70 = context;
        D_001F3F6C = secondary;
        D_001F3EEC = f;
        D_001F3EE5 = 0;
        D_001F3ED4 = b;
        D_001F3ED5 = g;
        D_001F3ED0 = 1;
    }
}
