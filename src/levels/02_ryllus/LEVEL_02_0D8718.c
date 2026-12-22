/* RAC5 role
 * Symbol: func_0D8718
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_002195A4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0E0760 draws the menu D_00344018, func_0DFBB0 returns its
 *   selected entry, func_025398 gives the item record, func_138860 returns
 *   localized text and func_0B5018 the layout rectangles. The page that fills
 *   the same menu sets D_002195A8 when an item can be bought and D_002195AA
 *   when the money is enough; the role of D_002195A0 is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D8718; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D8718 */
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

extern Menu D_00344018;
extern TextBox D_003440F8;
extern Game *D_00208C2C;
extern float D_002195B0;
extern Entry *D_002196C0;
extern int D_002195AC;
extern unsigned int D_002195A4;
extern unsigned char D_002195A8;
extern unsigned char D_002195AA;
extern unsigned char D_002195A0;
extern char D_00229480[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0AF5B0(unsigned int color);
extern Entry *func_0DFBB0(Menu *menu);
extern int func_0B4F68(unsigned int index, int enable);
extern void func_0B53B8(int list, unsigned int color, float angle);
extern int func_0B5018(unsigned int id, Rect *out, float value);
extern char *func_138860(int key);
extern void func_138630(char *text, unsigned int length);
extern int func_0AEF90(Rect *rect);
extern void func_0B1358(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D8108(void);
extern ItemRecord *func_025398(unsigned int index);
extern void func_0B1DD8(TextBox *box);
extern void func_0B1E10(TextBox *box);
extern int func_0E0FE8(Menu *menu);
extern void func_0AFA38(unsigned short *values);
extern void func_0B10A0(short x, short y, char *text);
extern void func_0E0760(Menu *menu);
extern void func_0AF9B8(void);
extern void func_0B3E60(int icon, Rect *rect, unsigned int color);
extern void func_0B17B0(short x, short y, char *text);
extern char *func_024FD0(unsigned int item, int slot);
extern void func_0AF5C0(unsigned char value);
extern int func_13A508(unsigned int id, Rect *rect, unsigned int color);
extern void func_0B01D0(short x, short y, char *text);

void func_0D8718(void)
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
    func_0AF5B0(0xFFFFFFFF);
    entry = func_0DFBB0(&D_00344018);
    func_0B4F68(0x559, 0);
    func_0B4F68(0x55A, 0);
    func_0B53B8(0x39, 0xFFFFFFFF, 0.0f);
    func_0B5018(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0B5018(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_138860(0x20F), 0xFF);
        func_138630(scratch.text, 0x20);
        func_0B1358(func_0AEF90(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_002195B0 == 1.0f && entry != 0) {
        part = D_00344018.part;
        index = func_0D8108();
        if (index != 0) {
            record = func_025398(index);
            if (record != 0) {
                if (record->text == 0x37A && D_00208C2C->mode == 2)
                    D_003440F8.text = func_138860(0x379);
                else
                    D_003440F8.text = func_138860(record->text);
            }
        }
        if (D_002196C0 != entry || D_002195AC != part) {
            func_0B1DD8(&D_003440F8);
            D_002195AC = part;
            D_002196C0 = entry;
        }
        if (func_0E0FE8(&D_00344018) == 0)
            func_0B1E10(&D_003440F8);
    }
    if (D_002195B0 != 1.0f)
        func_0AFA38(scissor);
    func_0B5018(0x22F, &line, 0.0f);
    func_0B10A0(func_0AEF90(&line), line.bottom, func_138860(0x1F5));
    func_0E0760(&D_00344018);
    func_0AF9B8();
    if (D_002195B0 != 1.0f)
        func_0AFA38(scissor);
    available = &D_002195A8;
    func_0B5018(0x220, &line, 0.0f);
    func_0B3E60(7, &line, 0xFFFFFFFF);
    if (D_00208C2C->money >= D_002195A4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0AF5B0(color);
    func_0B5018(0x223, &line, 0.0f);
    sprintf(text, D_00229480, func_138860(0x1F4), D_00208C2C->money);
    func_0B17B0(line.right, line.bottom, text);
    func_0AF5B0(0xFFFFFFFF);
    func_0B5018(0x221, &line, 0.0f);
    if (entry != 0) {
        func_024FD0(entry->item, -1);
        if (*available != 0) {
            func_0AF5C0(0);
            func_0B5018(0x225, &scratch.box.name, 0.0f);
            func_0AF5C0(1);
            func_0B5018(0x22A, &scratch.box.marker, 0.0f);
            func_13A508(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_002195AA != 0) {
            if (D_002195A0 != 0) {
                func_0B01D0(line.left, line.bottom, func_138860(0x1CB));
            } else {
                func_0B01D0(line.left, line.bottom, func_138860(0x1B7));
                func_0AF5B0(0xFF6060D0);
                func_0B01D0(line.left + 0x12, line.bottom, func_138860(0x1CC));
                func_0AF5B0(0xFFFFFFFF);
            }
        } else {
            func_0B01D0(line.left, line.bottom, func_138860(0x1B7));
            func_0AF5B0(0xFF6060D0);
            func_0B01D0(line.left + 0x12, line.bottom, func_138860(0x1CC));
            func_0AF5B0(0xFFFFFFFF);
        }
    }
    func_0B5018(0x21E, &line, 0.0f);
    func_0B17B0(line.right, line.bottom, func_138860(0x1BD));
    func_0AF9B8();
}
