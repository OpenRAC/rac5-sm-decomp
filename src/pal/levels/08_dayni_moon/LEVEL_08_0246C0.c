/* RAC5 role
 * Symbol: func_0246C0
 * Name: FormatItemText
 * Kind: inferred
 * Subsystem: Items
 * Confidence: medium
 * Behavior: Writes the text for an amount of an item into a buffer, singular or plural.
 *   Languages 8 and 9 put the item name before the amount.
 * Evidence: All three sprintf calls take their format from func_1439E8. The language is
 *   read at D_0023CB2C.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x024718
 */
typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_0023CB2C;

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
extern char *D_00256428[][2];
extern Info *func_024EF0(int a, int b);
extern void *func_024F50(int slot, int entry, int table);
extern char *func_1439E8(int a);
extern int sprintf(char *buf, const char *fmt, ...);

void func_0246C0(Obj *o, char *buf, int x, unsigned int kind, int n)
{
    Info *u;
    Info *w;
    int j;

    if (kind < 4) {
        u = func_024EF0(x, o->wF8);
        if (n == 1)
            sprintf(buf, func_1439E8(u->w28), 1);
        else
            sprintf(buf, func_1439E8(u->w2C), n);
        return;
    }
    w = func_024F50(x, 3, o->wF8);
    j = n != 1;
    if ((unsigned int)(D_0023CB2C->language - 8) < 2)
        sprintf(buf, func_1439E8((int)D_00256428[kind - 4][j]), func_1439E8(w->w10), n);
    else
        sprintf(buf, func_1439E8((int)D_00256428[kind - 4][j]), n, func_1439E8(w->w10));
}
