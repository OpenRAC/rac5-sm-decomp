/* RAC5 role
 * Symbol: func_0D1D88
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_002045E4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D9DD0 draws the menu D_0032CB18, func_0D9220 returns its
 *   selected entry, func_024A38 gives the item record, func_1324B0 returns
 *   localized text and func_0AE708 the layout rectangles. The page that fills
 *   the same menu sets D_002045E8 when an item can be bought and D_002045EA
 *   when the money is enough; the role of D_002045E0 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D1D88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D1D88 */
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

extern Menu D_0032CB18;
extern TextBox D_0032CBF8;
extern Game *D_001F3FAC;
extern float D_002045F0;
extern Entry *D_00204700;
extern int D_002045EC;
extern unsigned int D_002045E4;
extern unsigned char D_002045E8;
extern unsigned char D_002045EA;
extern unsigned char D_002045E0;
extern char D_00214500[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A8CA0(unsigned int color);
extern Entry *func_0D9220(Menu *menu);
extern int func_0AE658(unsigned int index, int enable);
extern void func_0AEAA8(int list, unsigned int color, float angle);
extern int func_0AE708(unsigned int id, Rect *out, float value);
extern char *func_1324B0(int key);
extern void func_132280(char *text, unsigned int length);
extern int func_0A8680(Rect *rect);
extern void func_0AAA48(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D1778(void);
extern ItemRecord *func_024A38(unsigned int index);
extern void func_0AB4C8(TextBox *box);
extern void func_0AB500(TextBox *box);
extern int func_0DA658(Menu *menu);
extern void func_0A9128(unsigned short *values);
extern void func_0AA790(short x, short y, char *text);
extern void func_0D9DD0(Menu *menu);
extern void func_0A90A8(void);
extern void func_0AD550(int icon, Rect *rect, unsigned int color);
extern void func_0AAEA0(short x, short y, char *text);
extern char *func_024670(unsigned int item, int slot);
extern void func_0A8CB0(unsigned char value);
extern int func_134158(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A98C0(short x, short y, char *text);

void func_0D1D88(void)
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
    func_0A8CA0(0xFFFFFFFF);
    entry = func_0D9220(&D_0032CB18);
    func_0AE658(0x559, 0);
    func_0AE658(0x55A, 0);
    func_0AEAA8(0x39, 0xFFFFFFFF, 0.0f);
    func_0AE708(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0AE708(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_1324B0(0x20F), 0xFF);
        func_132280(scratch.text, 0x20);
        func_0AAA48(func_0A8680(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_002045F0 == 1.0f && entry != 0) {
        part = D_0032CB18.part;
        index = func_0D1778();
        if (index != 0) {
            record = func_024A38(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001F3FAC->mode == 2)
                    D_0032CBF8.text = func_1324B0(0x379);
                else
                    D_0032CBF8.text = func_1324B0(record->text);
            }
        }
        if (D_00204700 != entry || D_002045EC != part) {
            func_0AB4C8(&D_0032CBF8);
            D_002045EC = part;
            D_00204700 = entry;
        }
        if (func_0DA658(&D_0032CB18) == 0)
            func_0AB500(&D_0032CBF8);
    }
    if (D_002045F0 != 1.0f)
        func_0A9128(scissor);
    func_0AE708(0x22F, &line, 0.0f);
    func_0AA790(func_0A8680(&line), line.bottom, func_1324B0(0x1F5));
    func_0D9DD0(&D_0032CB18);
    func_0A90A8();
    if (D_002045F0 != 1.0f)
        func_0A9128(scissor);
    available = &D_002045E8;
    func_0AE708(0x220, &line, 0.0f);
    func_0AD550(7, &line, 0xFFFFFFFF);
    if (D_001F3FAC->money >= D_002045E4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A8CA0(color);
    func_0AE708(0x223, &line, 0.0f);
    sprintf(text, D_00214500, func_1324B0(0x1F4), D_001F3FAC->money);
    func_0AAEA0(line.right, line.bottom, text);
    func_0A8CA0(0xFFFFFFFF);
    func_0AE708(0x221, &line, 0.0f);
    if (entry != 0) {
        func_024670(entry->item, -1);
        if (*available != 0) {
            func_0A8CB0(0);
            func_0AE708(0x225, &scratch.box.name, 0.0f);
            func_0A8CB0(1);
            func_0AE708(0x22A, &scratch.box.marker, 0.0f);
            func_134158(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_002045EA != 0) {
            if (D_002045E0 != 0) {
                func_0A98C0(line.left, line.bottom, func_1324B0(0x1CB));
            } else {
                func_0A98C0(line.left, line.bottom, func_1324B0(0x1B7));
                func_0A8CA0(0xFF6060D0);
                func_0A98C0(line.left + 0x12, line.bottom, func_1324B0(0x1CC));
                func_0A8CA0(0xFFFFFFFF);
            }
        } else {
            func_0A98C0(line.left, line.bottom, func_1324B0(0x1B7));
            func_0A8CA0(0xFF6060D0);
            func_0A98C0(line.left + 0x12, line.bottom, func_1324B0(0x1CC));
            func_0A8CA0(0xFFFFFFFF);
        }
    }
    func_0AE708(0x21E, &line, 0.0f);
    func_0AAEA0(line.right, line.bottom, func_1324B0(0x1BD));
    func_0A90A8();
}
