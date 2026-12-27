/* RAC5 role
 * Symbol: func_021538
 * Name: FormatItemDescription
 * Kind: inferred
 * Subsystem: Text
 * Confidence: medium
 * Behavior: Chooses singular or plural text and formats a count. Languages 8
 *   and 9 put the item name first in the two-value format.
 * Evidence: The setting at offset 0x3C selects the order of the sprintf
 *   arguments. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x021560
 */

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
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001A2C34;
extern char *D_001C2988[][2];
extern int func_021D50(unsigned int a, int b);
extern Info *func_021DB0(int a, int b, int c);
extern char *func_10F9D0(int a);
extern int sprintf(char *buf, const char *fmt, ...);

void func_021538(Obj *o, char *buf, int x, unsigned int kind, int n, int buf_size)
{
    Info *u;
    Info *w;
    int j;

    if (kind < 3) {
        u = (Info *)func_021D50(x, o->wF8);
        if (n == 1)
            sprintf(buf, func_10F9D0(u->w28), 1);
        else
            sprintf(buf, func_10F9D0(u->w2C), n);
        return;
    }
    w = func_021DB0(x, 2, o->wF8);
    j = n != 1;
    if (D_001A2C34->language == 8 || D_001A2C34->language == 9)
        sprintf(buf, func_10F9D0((int)D_001C2988[kind - 4][j]), func_10F9D0(w->w10), n);
    else
        sprintf(buf, func_10F9D0((int)D_001C2988[kind - 4][j]), n, func_10F9D0(w->w10));
}
