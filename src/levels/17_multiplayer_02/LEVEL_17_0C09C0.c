/* RAC5 role
 * Symbol: func_0C09C0
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001A5A94 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0C8A08 draws the menu D_0026BE98, func_0C7E58 returns its
 *   selected entry, func_021D80 gives the item record, func_10E8A8 returns
 *   localized text and func_09C2F0 the layout rectangles. The page that fills
 *   the same menu sets D_001A5A98 when an item can be bought and D_001A5A9A
 *   when the money is enough; the role of D_001A5A90 is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C09C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C09C0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int id;
    int icon;
    char pad8[0x1C];
    unsigned int item;
} Entry;

typedef struct {
    int id;
    char pad4[8];
    int text;
} ItemRecord;

typedef struct {
    Entry *entries;
    unsigned int count;
    unsigned int visible;
    int selected;
    int field_10;
    int part;
} Menu;

typedef struct {
    char pad0[0x14];
    char *text;
} TextBox;

typedef struct {
    char pad0[0x24];
    int mode;
    char pad28[0x1C40];
    unsigned int money;
} Game;

typedef union {
    char text[0x100];
    struct {
        Rect name;
        Rect marker;
    } box;
} Scratch;

extern Menu D_0026BE98;
extern TextBox D_0026BF78;
extern Game *D_001950B4;
extern float D_001A5AA0;
extern Entry *D_001A5BB0;
extern int D_001A5A9C;
extern unsigned int D_001A5A94;
extern unsigned char D_001A5A98;
extern unsigned char D_001A5A9A;
extern unsigned char D_001A5A90;
extern char D_001BC840[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_096858(unsigned int color);
extern Entry *func_0C7E58(Menu *menu);
extern int func_09C240(unsigned int index, int enable);
extern void func_09C690(int list, unsigned int color, float angle);
extern int func_09C2F0(unsigned int id, Rect *out, float value);
extern char *func_10E8A8(int key);
extern void func_10E678(char *text, unsigned int length);
extern int func_096208(Rect *rect);
extern void func_098630(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0C03B0(void);
extern ItemRecord *func_021D80(unsigned int index);
extern void func_0990B0(TextBox *box);
extern void func_0990E8(TextBox *box);
extern int func_0C9290(Menu *menu);
extern void func_096D10(unsigned short *values);
extern void func_098378(short x, short y, char *text);
extern void func_0C8A08(Menu *menu);
extern void func_096C90(void);
extern void func_09B138(int icon, Rect *rect, unsigned int color);
extern void func_098A88(short x, short y, char *text);
extern char *func_021A90(unsigned int item, int slot);
extern void func_096868(unsigned char value);
extern int func_110440(unsigned int id, Rect *rect, unsigned int color);
extern void func_0974A8(short x, short y, char *text);

void func_0C09C0(void)
{
    char text[0x100];
    Rect line;
    unsigned short scissor[4];
    Scratch scratch;
    Entry *entry;
    ItemRecord *record;
    unsigned int index;
    int part;
    unsigned int color;
    unsigned char *available;

    text[0] = 0;
    func_096858(0xFFFFFFFF);
    entry = func_0C7E58(&D_0026BE98);
    func_09C240(0x559, 0);
    func_09C240(0x55A, 0);
    func_09C690(0x39, 0xFFFFFFFF, 0.0f);
    func_09C2F0(0x221, &line, 0.0f);
    if (entry == 0) {
        func_09C2F0(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_10E8A8(0x20F), 0xFF);
        func_10E678(scratch.text, 0x20);
        func_098630(func_096208(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001A5AA0 == 1.0f && entry != 0) {
        part = D_0026BE98.part;
        index = func_0C03B0();
        if (index != 0) {
            record = func_021D80(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001950B4->mode == 2)
                    D_0026BF78.text = func_10E8A8(0x379);
                else
                    D_0026BF78.text = func_10E8A8(record->text);
            }
        }
        if (D_001A5BB0 != entry || D_001A5A9C != part) {
            func_0990B0(&D_0026BF78);
            D_001A5A9C = part;
            D_001A5BB0 = entry;
        }
        if (func_0C9290(&D_0026BE98) == 0)
            func_0990E8(&D_0026BF78);
    }
    if (D_001A5AA0 != 1.0f)
        func_096D10(scissor);
    func_09C2F0(0x22F, &line, 0.0f);
    func_098378(func_096208(&line), line.bottom, func_10E8A8(0x1F5));
    func_0C8A08(&D_0026BE98);
    func_096C90();
    if (D_001A5AA0 != 1.0f)
        func_096D10(scissor);
    available = &D_001A5A98;
    func_09C2F0(0x220, &line, 0.0f);
    func_09B138(7, &line, 0xFFFFFFFF);
    if (D_001950B4->money >= D_001A5A94)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_096858(color);
    func_09C2F0(0x223, &line, 0.0f);
    sprintf(text, D_001BC840, func_10E8A8(0x1F4), D_001950B4->money);
    func_098A88(line.right, line.bottom, text);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x221, &line, 0.0f);
    if (entry != 0) {
        func_021A90(entry->item, -1);
        if (*available != 0) {
            func_096868(0);
            func_09C2F0(0x225, &scratch.box.name, 0.0f);
            func_096868(1);
            func_09C2F0(0x22A, &scratch.box.marker, 0.0f);
            func_110440(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001A5A9A != 0) {
            if (D_001A5A90 != 0) {
                func_0974A8(line.left, line.bottom, func_10E8A8(0x1CB));
            } else {
                func_0974A8(line.left, line.bottom, func_10E8A8(0x1B7));
                func_096858(0xFF6060D0);
                func_0974A8(line.left + 0x12, line.bottom, func_10E8A8(0x1CC));
                func_096858(0xFFFFFFFF);
            }
        } else {
            func_0974A8(line.left, line.bottom, func_10E8A8(0x1B7));
            func_096858(0xFF6060D0);
            func_0974A8(line.left + 0x12, line.bottom, func_10E8A8(0x1CC));
            func_096858(0xFFFFFFFF);
        }
    }
    func_09C2F0(0x21E, &line, 0.0f);
    func_098A88(line.right, line.bottom, func_10E8A8(0x1BD));
    func_096C90();
}
