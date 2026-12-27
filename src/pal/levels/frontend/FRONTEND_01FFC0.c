/* RAC5 role
 * Symbol: func_01FFC0
 * Name: LoadMenuText
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Load the chosen language and fill the level names, descriptions and
 *   multiplayer instructions. Substitute the special level in slot 6 when available.
 * Evidence: LoadLocalisationTable precedes the copies for levels 1 through 10. Texts
 *   0x18EA and 0x18EB describe combat and capture the flag. The last group covers Martian
 *   cows.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0210F0
 */
typedef struct Tbl {
    char pad0[0x1B4];
    char (*name)[0x40];
    char (*desc)[0x40];
    char *text;
} Tbl;

typedef struct Menu {
    char pad0[0x3C];
    unsigned int f3c;
} Menu;

extern char D_001E5940[];
extern char D_001B7940[];
extern char D_00109BC8[];
extern char D_00109BE8[];
extern char D_0002FF98[];
extern Menu *D_00027E9C;
extern Tbl *D_0010BE50;

extern char *strncpy(char *d, const char *s, unsigned int n);
extern int func_01F700(char *a, unsigned int b, unsigned int c, unsigned int d);
extern int func_01F9A0(char *a, int b, int c);
extern int func_01F8E0(char *a, char *b);
extern char *func_01FDD0(int a, int b);
extern char *func_01FE90(int a);
extern char *func_01F778(int a);
extern int func_0033A0(int a);

void func_01FFC0(void)
{
    unsigned int f;
    unsigned int i;
    char *m = D_001E5940;

    f = 0;
    if (D_00027E9C != 0)
        f = D_00027E9C->f3c;
    func_01F700(m, D_001B7940, D_00109BC8, 0x2E000);
    if (func_01F9A0(m, f & 0xFF, 1) != 0)
        func_01F8E0(m, D_0002FF98);
    for (i = 1; i < 11; i++) {
        strncpy(D_0010BE50->name[i], func_01FDD0(i, 0), 0x40);
        strncpy(D_0010BE50->desc[i], func_01FE90(i), 0x40);
    }
    if (func_0033A0(0x17) != 0) {
        strncpy(D_0010BE50->name[6], func_01FDD0(0x17, 1), 0x40);
        strncpy(D_0010BE50->desc[6], D_00109BE8, 0x40);
    }
    strncpy(D_0010BE50->text + 0x0, func_01F778(0x18EA), 0x100);
    strncpy(D_0010BE50->text + 0x100, func_01F778(0x172D), 0x100);
    strncpy(D_0010BE50->text + 0x200, func_01F778(0x172B), 0x100);
    D_0010BE50->text[0xB00] = D_00109BE8[0];
    D_0010BE50->text[0x400] = D_00109BE8[0];
    strncpy(D_0010BE50->text + 0x800, func_01F778(0x18EB), 0x100);
    strncpy(D_0010BE50->text + 0x900, func_01F778(0x172D), 0x100);
    strncpy(D_0010BE50->text + 0xA00, func_01F778(0x172B), 0x100);
    D_0010BE50->text[0xB00] = D_00109BE8[0];
    D_0010BE50->text[0xC00] = D_00109BE8[0];
    strncpy(D_0010BE50->text + 0x1000, func_01F778(0x18EC), 0x100);
    strncpy(D_0010BE50->text + 0x1100, func_01F778(0x18ED), 0x100);
    strncpy(D_0010BE50->text + 0x1200, func_01F778(0x18EE), 0x100);
    strncpy(D_0010BE50->text + 0x1300, func_01F778(0x18EF), 0x100);
    strncpy(D_0010BE50->text + 0x1400, func_01F778(0x18F0), 0x100);
    strncpy(D_0010BE50->text + 0x1500, func_01F778(0x18E9), 0x100);
    D_0010BE50->text[0x1600] = D_00109BE8[0];
    strncpy(D_0010BE50->text + 0x2000, func_01F778(0x18F1), 0x100);
    strncpy(D_0010BE50->text + 0x2100, func_01F778(0x18F2), 0x100);
    strncpy(D_0010BE50->text + 0x2200, func_01F778(0x18F3), 0x100);
    strncpy(D_0010BE50->text + 0x2300, func_01F778(0x18F4), 0x100);
    strncpy(D_0010BE50->text + 0x2400, func_01F778(0x18F5), 0x100);
    strncpy(D_0010BE50->text + 0x2500, func_01F778(0x18E9), 0x100);
    D_0010BE50->text[0x2600] = D_00109BE8[0];
    strncpy(D_0010BE50->text + 0x3000, func_01F778(0x18F6), 0x100);
    strncpy(D_0010BE50->text + 0x3100, func_01F778(0x18F7), 0x100);
    strncpy(D_0010BE50->text + 0x3200, func_01F778(0x18F9), 0x100);
    D_0010BE50->text[0x3300] = D_00109BE8[0];
    strncpy(D_0010BE50->text + 0x4000, func_01F778(0x18FB), 0x100);
    strncpy(D_0010BE50->text + 0x4100, func_01F778(0x18FC), 0x100);
    strncpy(D_0010BE50->text + 0x4200, func_01F778(0x18FD), 0x100);
    strncpy(D_0010BE50->text + 0x4300, func_01F778(0x18FE), 0x100);
    strncpy(D_0010BE50->text + 0x4400, func_01F778(0x18FF), 0x100);
    D_0010BE50->text[0x4500] = D_00109BE8[0];
}
