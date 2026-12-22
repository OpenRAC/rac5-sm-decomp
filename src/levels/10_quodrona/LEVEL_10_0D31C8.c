/* RAC5 role
 * Symbol: func_0D31C8
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_0020D5E4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0DB210 draws the menu D_00335F18, func_0DA660 returns its
 *   selected entry, func_0243A0 gives the item record, func_130310 returns
 *   localized text and func_0AF820 the layout rectangles. The page that fills
 *   the same menu sets D_0020D5E8 when an item can be bought and D_0020D5EA
 *   when the money is enough; the role of D_0020D5E0 is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D31C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D31C8 */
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

extern Menu D_00335F18;
extern TextBox D_00335FF8;
extern Game *D_001FCFAC;
extern float D_0020D5F0;
extern Entry *D_0020D700;
extern int D_0020D5EC;
extern unsigned int D_0020D5E4;
extern unsigned char D_0020D5E8;
extern unsigned char D_0020D5EA;
extern unsigned char D_0020D5E0;
extern char D_0021D480[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A9DB8(unsigned int color);
extern Entry *func_0DA660(Menu *menu);
extern int func_0AF770(unsigned int index, int enable);
extern void func_0AFBC0(int list, unsigned int color, float angle);
extern int func_0AF820(unsigned int id, Rect *out, float value);
extern char *func_130310(int key);
extern void func_1300E0(char *text, unsigned int length);
extern int func_0A9798(Rect *rect);
extern void func_0ABB60(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D2BB8(void);
extern ItemRecord *func_0243A0(unsigned int index);
extern void func_0AC5E0(TextBox *box);
extern void func_0AC618(TextBox *box);
extern int func_0DBA98(Menu *menu);
extern void func_0AA240(unsigned short *values);
extern void func_0AB8A8(short x, short y, char *text);
extern void func_0DB210(Menu *menu);
extern void func_0AA1C0(void);
extern void func_0AE668(int icon, Rect *rect, unsigned int color);
extern void func_0ABFB8(short x, short y, char *text);
extern char *func_023FD8(unsigned int item, int slot);
extern void func_0A9DC8(unsigned char value);
extern int func_131FD8(unsigned int id, Rect *rect, unsigned int color);
extern void func_0AA9D8(short x, short y, char *text);

void func_0D31C8(void)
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
    func_0A9DB8(0xFFFFFFFF);
    entry = func_0DA660(&D_00335F18);
    func_0AF770(0x559, 0);
    func_0AF770(0x55A, 0);
    func_0AFBC0(0x39, 0xFFFFFFFF, 0.0f);
    func_0AF820(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0AF820(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_130310(0x20F), 0xFF);
        func_1300E0(scratch.text, 0x20);
        func_0ABB60(func_0A9798(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_0020D5F0 == 1.0f && entry != 0) {
        part = D_00335F18.part;
        index = func_0D2BB8();
        if (index != 0) {
            record = func_0243A0(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001FCFAC->mode == 2)
                    D_00335FF8.text = func_130310(0x379);
                else
                    D_00335FF8.text = func_130310(record->text);
            }
        }
        if (D_0020D700 != entry || D_0020D5EC != part) {
            func_0AC5E0(&D_00335FF8);
            D_0020D5EC = part;
            D_0020D700 = entry;
        }
        if (func_0DBA98(&D_00335F18) == 0)
            func_0AC618(&D_00335FF8);
    }
    if (D_0020D5F0 != 1.0f)
        func_0AA240(scissor);
    func_0AF820(0x22F, &line, 0.0f);
    func_0AB8A8(func_0A9798(&line), line.bottom, func_130310(0x1F5));
    func_0DB210(&D_00335F18);
    func_0AA1C0();
    if (D_0020D5F0 != 1.0f)
        func_0AA240(scissor);
    available = &D_0020D5E8;
    func_0AF820(0x220, &line, 0.0f);
    func_0AE668(7, &line, 0xFFFFFFFF);
    if (D_001FCFAC->money >= D_0020D5E4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A9DB8(color);
    func_0AF820(0x223, &line, 0.0f);
    sprintf(text, D_0021D480, func_130310(0x1F4), D_001FCFAC->money);
    func_0ABFB8(line.right, line.bottom, text);
    func_0A9DB8(0xFFFFFFFF);
    func_0AF820(0x221, &line, 0.0f);
    if (entry != 0) {
        func_023FD8(entry->item, -1);
        if (*available != 0) {
            func_0A9DC8(0);
            func_0AF820(0x225, &scratch.box.name, 0.0f);
            func_0A9DC8(1);
            func_0AF820(0x22A, &scratch.box.marker, 0.0f);
            func_131FD8(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0020D5EA != 0) {
            if (D_0020D5E0 != 0) {
                func_0AA9D8(line.left, line.bottom, func_130310(0x1CB));
            } else {
                func_0AA9D8(line.left, line.bottom, func_130310(0x1B7));
                func_0A9DB8(0xFF6060D0);
                func_0AA9D8(line.left + 0x12, line.bottom, func_130310(0x1CC));
                func_0A9DB8(0xFFFFFFFF);
            }
        } else {
            func_0AA9D8(line.left, line.bottom, func_130310(0x1B7));
            func_0A9DB8(0xFF6060D0);
            func_0AA9D8(line.left + 0x12, line.bottom, func_130310(0x1CC));
            func_0A9DB8(0xFFFFFFFF);
        }
    }
    func_0AF820(0x21E, &line, 0.0f);
    func_0ABFB8(line.right, line.bottom, func_130310(0x1BD));
    func_0AA1C0();
}
