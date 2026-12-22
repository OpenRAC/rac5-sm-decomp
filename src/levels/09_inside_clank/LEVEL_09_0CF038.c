/* RAC5 role
 * Symbol: func_0CF038
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001EE3E4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D7080 draws the menu D_00314298, func_0D64D0 returns its
 *   selected entry, func_023D30 gives the item record, func_12B448 returns
 *   localized text and func_0AB9B8 the layout rectangles. The page that fills
 *   the same menu sets D_001EE3E8 when an item can be bought and D_001EE3EA
 *   when the money is enough; the role of D_001EE3E0 is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CF038; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CF038 */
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

extern Menu D_00314298;
extern TextBox D_00314378;
extern Game *D_001DDDAC;
extern float D_001EE3F0;
extern Entry *D_001EE500;
extern int D_001EE3EC;
extern unsigned int D_001EE3E4;
extern unsigned char D_001EE3E8;
extern unsigned char D_001EE3EA;
extern unsigned char D_001EE3E0;
extern char D_001FE100[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A5F50(unsigned int color);
extern Entry *func_0D64D0(Menu *menu);
extern int func_0AB908(unsigned int index, int enable);
extern void func_0ABD58(int list, unsigned int color, float angle);
extern int func_0AB9B8(unsigned int id, Rect *out, float value);
extern char *func_12B448(int key);
extern void func_12B218(char *text, unsigned int length);
extern int func_0A5930(Rect *rect);
extern void func_0A7CF8(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0CEA28(void);
extern ItemRecord *func_023D30(unsigned int index);
extern void func_0A8778(TextBox *box);
extern void func_0A87B0(TextBox *box);
extern int func_0D7908(Menu *menu);
extern void func_0A63D8(unsigned short *values);
extern void func_0A7A40(short x, short y, char *text);
extern void func_0D7080(Menu *menu);
extern void func_0A6358(void);
extern void func_0AA800(int icon, Rect *rect, unsigned int color);
extern void func_0A8150(short x, short y, char *text);
extern char *func_023968(unsigned int item, int slot);
extern void func_0A5F60(unsigned char value);
extern int func_12D0F0(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A6B70(short x, short y, char *text);

void func_0CF038(void)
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
    func_0A5F50(0xFFFFFFFF);
    entry = func_0D64D0(&D_00314298);
    func_0AB908(0x559, 0);
    func_0AB908(0x55A, 0);
    func_0ABD58(0x39, 0xFFFFFFFF, 0.0f);
    func_0AB9B8(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0AB9B8(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_12B448(0x20F), 0xFF);
        func_12B218(scratch.text, 0x20);
        func_0A7CF8(func_0A5930(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001EE3F0 == 1.0f && entry != 0) {
        part = D_00314298.part;
        index = func_0CEA28();
        if (index != 0) {
            record = func_023D30(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001DDDAC->mode == 2)
                    D_00314378.text = func_12B448(0x379);
                else
                    D_00314378.text = func_12B448(record->text);
            }
        }
        if (D_001EE500 != entry || D_001EE3EC != part) {
            func_0A8778(&D_00314378);
            D_001EE3EC = part;
            D_001EE500 = entry;
        }
        if (func_0D7908(&D_00314298) == 0)
            func_0A87B0(&D_00314378);
    }
    if (D_001EE3F0 != 1.0f)
        func_0A63D8(scissor);
    func_0AB9B8(0x22F, &line, 0.0f);
    func_0A7A40(func_0A5930(&line), line.bottom, func_12B448(0x1F5));
    func_0D7080(&D_00314298);
    func_0A6358();
    if (D_001EE3F0 != 1.0f)
        func_0A63D8(scissor);
    available = &D_001EE3E8;
    func_0AB9B8(0x220, &line, 0.0f);
    func_0AA800(7, &line, 0xFFFFFFFF);
    if (D_001DDDAC->money >= D_001EE3E4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A5F50(color);
    func_0AB9B8(0x223, &line, 0.0f);
    sprintf(text, D_001FE100, func_12B448(0x1F4), D_001DDDAC->money);
    func_0A8150(line.right, line.bottom, text);
    func_0A5F50(0xFFFFFFFF);
    func_0AB9B8(0x221, &line, 0.0f);
    if (entry != 0) {
        func_023968(entry->item, -1);
        if (*available != 0) {
            func_0A5F60(0);
            func_0AB9B8(0x225, &scratch.box.name, 0.0f);
            func_0A5F60(1);
            func_0AB9B8(0x22A, &scratch.box.marker, 0.0f);
            func_12D0F0(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001EE3EA != 0) {
            if (D_001EE3E0 != 0) {
                func_0A6B70(line.left, line.bottom, func_12B448(0x1CB));
            } else {
                func_0A6B70(line.left, line.bottom, func_12B448(0x1B7));
                func_0A5F50(0xFF6060D0);
                func_0A6B70(line.left + 0x12, line.bottom, func_12B448(0x1CC));
                func_0A5F50(0xFFFFFFFF);
            }
        } else {
            func_0A6B70(line.left, line.bottom, func_12B448(0x1B7));
            func_0A5F50(0xFF6060D0);
            func_0A6B70(line.left + 0x12, line.bottom, func_12B448(0x1CC));
            func_0A5F50(0xFFFFFFFF);
        }
    }
    func_0AB9B8(0x21E, &line, 0.0f);
    func_0A8150(line.right, line.bottom, func_12B448(0x1BD));
    func_0A6358();
}
