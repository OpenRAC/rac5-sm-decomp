/* RAC5 role
 * Symbol: func_0D3DE8
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_002188E4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0DBE30 draws the menu D_00342418, func_0DB280 returns its
 *   selected entry, func_025000 gives the item record, func_1354B0 returns
 *   localized text and func_0B0708 the layout rectangles. The page that fills
 *   the same menu sets D_002188E8 when an item can be bought and D_002188EA
 *   when the money is enough; the role of D_002188E0 is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D3DE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D3DE8 */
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

extern Menu D_00342418;
extern TextBox D_003424F8;
extern Game *D_002082AC;
extern float D_002188F0;
extern Entry *D_00218A00;
extern int D_002188EC;
extern unsigned int D_002188E4;
extern unsigned char D_002188E8;
extern unsigned char D_002188EA;
extern unsigned char D_002188E0;
extern char D_00229200[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0AACA0(unsigned int color);
extern Entry *func_0DB280(Menu *menu);
extern int func_0B0658(unsigned int index, int enable);
extern void func_0B0AA8(int list, unsigned int color, float angle);
extern int func_0B0708(unsigned int id, Rect *out, float value);
extern char *func_1354B0(int key);
extern void func_135280(char *text, unsigned int length);
extern int func_0AA680(Rect *rect);
extern void func_0ACA48(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D37D8(void);
extern ItemRecord *func_025000(unsigned int index);
extern void func_0AD4C8(TextBox *box);
extern void func_0AD500(TextBox *box);
extern int func_0DC6B8(Menu *menu);
extern void func_0AB128(unsigned short *values);
extern void func_0AC790(short x, short y, char *text);
extern void func_0DBE30(Menu *menu);
extern void func_0AB0A8(void);
extern void func_0AF550(int icon, Rect *rect, unsigned int color);
extern void func_0ACEA0(short x, short y, char *text);
extern char *func_024C38(unsigned int item, int slot);
extern void func_0AACB0(unsigned char value);
extern int func_137158(unsigned int id, Rect *rect, unsigned int color);
extern void func_0AB8C0(short x, short y, char *text);

void func_0D3DE8(void)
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
    func_0AACA0(0xFFFFFFFF);
    entry = func_0DB280(&D_00342418);
    func_0B0658(0x559, 0);
    func_0B0658(0x55A, 0);
    func_0B0AA8(0x39, 0xFFFFFFFF, 0.0f);
    func_0B0708(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0B0708(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_1354B0(0x20F), 0xFF);
        func_135280(scratch.text, 0x20);
        func_0ACA48(func_0AA680(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_002188F0 == 1.0f && entry != 0) {
        part = D_00342418.part;
        index = func_0D37D8();
        if (index != 0) {
            record = func_025000(index);
            if (record != 0) {
                if (record->text == 0x37A && D_002082AC->mode == 2)
                    D_003424F8.text = func_1354B0(0x379);
                else
                    D_003424F8.text = func_1354B0(record->text);
            }
        }
        if (D_00218A00 != entry || D_002188EC != part) {
            func_0AD4C8(&D_003424F8);
            D_002188EC = part;
            D_00218A00 = entry;
        }
        if (func_0DC6B8(&D_00342418) == 0)
            func_0AD500(&D_003424F8);
    }
    if (D_002188F0 != 1.0f)
        func_0AB128(scissor);
    func_0B0708(0x22F, &line, 0.0f);
    func_0AC790(func_0AA680(&line), line.bottom, func_1354B0(0x1F5));
    func_0DBE30(&D_00342418);
    func_0AB0A8();
    if (D_002188F0 != 1.0f)
        func_0AB128(scissor);
    available = &D_002188E8;
    func_0B0708(0x220, &line, 0.0f);
    func_0AF550(7, &line, 0xFFFFFFFF);
    if (D_002082AC->money >= D_002188E4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0AACA0(color);
    func_0B0708(0x223, &line, 0.0f);
    sprintf(text, D_00229200, func_1354B0(0x1F4), D_002082AC->money);
    func_0ACEA0(line.right, line.bottom, text);
    func_0AACA0(0xFFFFFFFF);
    func_0B0708(0x221, &line, 0.0f);
    if (entry != 0) {
        func_024C38(entry->item, -1);
        if (*available != 0) {
            func_0AACB0(0);
            func_0B0708(0x225, &scratch.box.name, 0.0f);
            func_0AACB0(1);
            func_0B0708(0x22A, &scratch.box.marker, 0.0f);
            func_137158(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_002188EA != 0) {
            if (D_002188E0 != 0) {
                func_0AB8C0(line.left, line.bottom, func_1354B0(0x1CB));
            } else {
                func_0AB8C0(line.left, line.bottom, func_1354B0(0x1B7));
                func_0AACA0(0xFF6060D0);
                func_0AB8C0(line.left + 0x12, line.bottom, func_1354B0(0x1CC));
                func_0AACA0(0xFFFFFFFF);
            }
        } else {
            func_0AB8C0(line.left, line.bottom, func_1354B0(0x1B7));
            func_0AACA0(0xFF6060D0);
            func_0AB8C0(line.left + 0x12, line.bottom, func_1354B0(0x1CC));
            func_0AACA0(0xFFFFFFFF);
        }
    }
    func_0B0708(0x21E, &line, 0.0f);
    func_0ACEA0(line.right, line.bottom, func_1354B0(0x1BD));
    func_0AB0A8();
}
