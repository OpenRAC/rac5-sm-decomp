/* RAC5 role
 * Symbol: func_0D7620
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_0021DAA4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0DF690 draws the menu D_00347318, func_0DEAE0 returns its
 *   selected entry, func_0246B8 gives the item record, func_13E930 returns
 *   localized text and func_0B3958 the layout rectangles. The page that fills
 *   the same menu sets D_0021DAA8 when an item can be bought and D_0021DAAA
 *   when the money is enough; the role of D_0021DAA0 is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D7620; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D7620 */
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

extern Menu D_00347318;
extern TextBox D_003473F8;
extern Game *D_0020D12C;
extern float D_0021DAB0;
extern Entry *D_0021DBC0;
extern int D_0021DAAC;
extern unsigned int D_0021DAA4;
extern unsigned char D_0021DAA8;
extern unsigned char D_0021DAAA;
extern unsigned char D_0021DAA0;
extern char D_0022DE80[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0ADEF0(unsigned int color);
extern Entry *func_0DEAE0(Menu *menu);
extern int func_0B38A8(unsigned int index, int enable);
extern void func_0B3CF8(int list, unsigned int color, float angle);
extern int func_0B3958(unsigned int id, Rect *out, float value);
extern char *func_13E930(int key);
extern void func_13E700(char *text, unsigned int length);
extern int func_0AD890(Rect *rect);
extern void func_0AFC98(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D7010(void);
extern ItemRecord *func_0246B8(unsigned int index);
extern void func_0B0718(TextBox *box);
extern void func_0B0750(TextBox *box);
extern int func_0DFF18(Menu *menu);
extern void func_0AE378(unsigned short *values);
extern void func_0AF9E0(short x, short y, char *text);
extern void func_0DF690(Menu *menu);
extern void func_0AE2F8(void);
extern void func_0B27A0(int icon, Rect *rect, unsigned int color);
extern void func_0B00F0(short x, short y, char *text);
extern char *func_0242F0(unsigned int item, int slot);
extern void func_0ADF00(unsigned char value);
extern int func_1405D8(unsigned int id, Rect *rect, unsigned int color);
extern void func_0AEB10(short x, short y, char *text);

void func_0D7620(void)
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
    func_0ADEF0(0xFFFFFFFF);
    entry = func_0DEAE0(&D_00347318);
    func_0B38A8(0x559, 0);
    func_0B38A8(0x55A, 0);
    func_0B3CF8(0x39, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0B3958(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_13E930(0x20F), 0xFF);
        func_13E700(scratch.text, 0x20);
        func_0AFC98(func_0AD890(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_0021DAB0 == 1.0f && entry != 0) {
        part = D_00347318.part;
        index = func_0D7010();
        if (index != 0) {
            record = func_0246B8(index);
            if (record != 0) {
                if (record->text == 0x37A && D_0020D12C->mode == 2)
                    D_003473F8.text = func_13E930(0x379);
                else
                    D_003473F8.text = func_13E930(record->text);
            }
        }
        if (D_0021DBC0 != entry || D_0021DAAC != part) {
            func_0B0718(&D_003473F8);
            D_0021DAAC = part;
            D_0021DBC0 = entry;
        }
        if (func_0DFF18(&D_00347318) == 0)
            func_0B0750(&D_003473F8);
    }
    if (D_0021DAB0 != 1.0f)
        func_0AE378(scissor);
    func_0B3958(0x22F, &line, 0.0f);
    func_0AF9E0(func_0AD890(&line), line.bottom, func_13E930(0x1F5));
    func_0DF690(&D_00347318);
    func_0AE2F8();
    if (D_0021DAB0 != 1.0f)
        func_0AE378(scissor);
    available = &D_0021DAA8;
    func_0B3958(0x220, &line, 0.0f);
    func_0B27A0(7, &line, 0xFFFFFFFF);
    if (D_0020D12C->money >= D_0021DAA4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0ADEF0(color);
    func_0B3958(0x223, &line, 0.0f);
    sprintf(text, D_0022DE80, func_13E930(0x1F4), D_0020D12C->money);
    func_0B00F0(line.right, line.bottom, text);
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x221, &line, 0.0f);
    if (entry != 0) {
        func_0242F0(entry->item, -1);
        if (*available != 0) {
            func_0ADF00(0);
            func_0B3958(0x225, &scratch.box.name, 0.0f);
            func_0ADF00(1);
            func_0B3958(0x22A, &scratch.box.marker, 0.0f);
            func_1405D8(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0021DAAA != 0) {
            if (D_0021DAA0 != 0) {
                func_0AEB10(line.left, line.bottom, func_13E930(0x1CB));
            } else {
                func_0AEB10(line.left, line.bottom, func_13E930(0x1B7));
                func_0ADEF0(0xFF6060D0);
                func_0AEB10(line.left + 0x12, line.bottom, func_13E930(0x1CC));
                func_0ADEF0(0xFFFFFFFF);
            }
        } else {
            func_0AEB10(line.left, line.bottom, func_13E930(0x1B7));
            func_0ADEF0(0xFF6060D0);
            func_0AEB10(line.left + 0x12, line.bottom, func_13E930(0x1CC));
            func_0ADEF0(0xFFFFFFFF);
        }
    }
    func_0B3958(0x21E, &line, 0.0f);
    func_0B00F0(line.right, line.bottom, func_13E930(0x1BD));
    func_0AE2F8();
}
