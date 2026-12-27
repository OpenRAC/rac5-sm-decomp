/* RAC5 role
 * Symbol: func_022548
 * Name: FormatItemText
 * Kind: inferred
 * Subsystem: Items
 * Confidence: medium
 * Behavior: Writes the text for an amount of an item into a buffer, singular or plural.
 *   Languages 8 and 9 put the item name before the amount.
 * Evidence: All three sprintf calls take their format from func_128B80. The language is
 *   read at D_001E2EAC.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0225A0
 */
typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_001E2EAC;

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
extern char *D_001FB628[][2];
extern Info *func_022D78(int a, int b);
extern void *func_022DD8(int slot, int entry, int table);
extern char *func_128B80(int a);
extern int sprintf(char *buf, const char *fmt, ...);

void func_022548(Obj *o, char *buf, int x, unsigned int kind, int n)
{
    Info *u;
    Info *w;
    int j;

    if (kind < 4) {
        u = func_022D78(x, o->wF8);
        if (n == 1)
            sprintf(buf, func_128B80(u->w28), 1);
        else
            sprintf(buf, func_128B80(u->w2C), n);
        return;
    }
    w = func_022DD8(x, 3, o->wF8);
    j = n != 1;
    if ((unsigned int)(D_001E2EAC->language - 8) < 2)
        sprintf(buf, func_128B80((int)D_001FB628[kind - 4][j]), func_128B80(w->w10), n);
    else
        sprintf(buf, func_128B80((int)D_001FB628[kind - 4][j]), n, func_128B80(w->w10));
}
