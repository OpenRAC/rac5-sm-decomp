/* RAC5 role
 * Symbol: func_023FA8
 * Name: FormatItemText
 * Kind: inferred
 * Subsystem: Items
 * Confidence: medium
 * Behavior: Writes the text for an amount of an item into a buffer, singular or plural.
 *   Languages 8 and 9 put the item name before the amount.
 * Evidence: All three sprintf calls take their format from func_1324B0. The language is
 *   read at D_001F3FAC.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x024000
 */
typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_001F3FAC;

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
extern char *D_0020C7A8[][2];
extern Info *func_024670(int a, int b);
extern void *func_0246D0(int slot, int entry, int table);
extern char *func_1324B0(int a);
extern int sprintf(char *buf, const char *fmt, ...);

void func_023FA8(Obj *o, char *buf, int x, unsigned int kind, int n)
{
    Info *u;
    Info *w;
    int j;

    if (kind < 4) {
        u = func_024670(x, o->wF8);
        if (n == 1)
            sprintf(buf, func_1324B0(u->w28), 1);
        else
            sprintf(buf, func_1324B0(u->w2C), n);
        return;
    }
    w = func_0246D0(x, 3, o->wF8);
    j = n != 1;
    if ((unsigned int)(D_001F3FAC->language - 8) < 2)
        sprintf(buf, func_1324B0((int)D_0020C7A8[kind - 4][j]), func_1324B0(w->w10), n);
    else
        sprintf(buf, func_1324B0((int)D_0020C7A8[kind - 4][j]), n, func_1324B0(w->w10));
}
