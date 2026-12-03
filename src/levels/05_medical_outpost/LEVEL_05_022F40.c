/* LEVEL_05:0x022F40 -- placement copy of LEVEL_01_023FA8.c: formats a localized description string for an item into a buffer. */
typedef struct {
    char pad0[0x10];
    int w10;
    char pad14[0x14];
    int w28;
    int w2C;
} Info;
typedef struct {
    char pad0[0xF8];
    int wF8;
} Obj;
extern char *D_001FB6A8[][2];
extern Info *func_023608(int a, int b);
extern void *func_023668(int slot, int entry, int table);
extern char *func_12DE28(int a);
extern int sprintf(char *buf, const char *fmt, ...);

void func_022F40(Obj *o, char *buf, int x, unsigned int kind, int n)
{
    Info *u;
    Info *w;
    int j;

    if (kind < 4) {
        u = func_023608(x, o->wF8);
        if (n == 1)
            sprintf(buf, func_12DE28(u->w28), 1);
        else
            sprintf(buf, func_12DE28(u->w2C), n);
        return;
    }
    w = func_023668(x, 3, o->wF8);
    j = n != 1;
    sprintf(buf, func_12DE28((int)D_001FB6A8[kind - 4][j]), n, func_12DE28(w->w10));
}
