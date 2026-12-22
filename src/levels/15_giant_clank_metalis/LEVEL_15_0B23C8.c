/* RAC5 role
 * Symbol: func_0B23C8
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_00159264 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0BA410 draws the menu D_00244358, func_0B9860 returns its
 *   selected entry, func_01EDA0 gives the item record, func_0F1378 returns
 *   localized text and func_08EFD0 the layout rectangles. The page that fills
 *   the same menu sets D_00159268 when an item can be bought and D_0015926A
 *   when the money is enough; the role of D_00159260 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B23C8, LEVEL_21.REL + 0x0B23C8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B23C8 */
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

extern Menu D_00244358;
extern TextBox D_00244438;
extern Game *D_00148C2C;
extern float D_00159270;
extern Entry *D_00159380;
extern int D_0015926C;
extern unsigned int D_00159264;
extern unsigned char D_00159268;
extern unsigned char D_0015926A;
extern unsigned char D_00159260;
extern char D_00168C80[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_089568(unsigned int color);
extern Entry *func_0B9860(Menu *menu);
extern int func_08EF20(unsigned int index, int enable);
extern void func_08F370(int list, unsigned int color, float angle);
extern int func_08EFD0(unsigned int id, Rect *out, float value);
extern char *func_0F1378(int key);
extern void func_0F1148(char *text, unsigned int length);
extern int func_088F48(Rect *rect);
extern void func_08B310(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0B1DB8(void);
extern ItemRecord *func_01EDA0(unsigned int index);
extern void func_08BD90(TextBox *box);
extern void func_08BDC8(TextBox *box);
extern int func_0BAC98(Menu *menu);
extern void func_0899F0(unsigned short *values);
extern void func_08B058(short x, short y, char *text);
extern void func_0BA410(Menu *menu);
extern void func_089970(void);
extern void func_08DE18(int icon, Rect *rect, unsigned int color);
extern void func_08B768(short x, short y, char *text);
extern char *func_01E9D8(unsigned int item, int slot);
extern void func_089578(unsigned char value);
extern int func_0F3020(unsigned int id, Rect *rect, unsigned int color);
extern void func_08A188(short x, short y, char *text);

void func_0B23C8(void)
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
    func_089568(0xFFFFFFFF);
    entry = func_0B9860(&D_00244358);
    func_08EF20(0x559, 0);
    func_08EF20(0x55A, 0);
    func_08F370(0x39, 0xFFFFFFFF, 0.0f);
    func_08EFD0(0x221, &line, 0.0f);
    if (entry == 0) {
        func_08EFD0(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_0F1378(0x20F), 0xFF);
        func_0F1148(scratch.text, 0x20);
        func_08B310(func_088F48(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_00159270 == 1.0f && entry != 0) {
        part = D_00244358.part;
        index = func_0B1DB8();
        if (index != 0) {
            record = func_01EDA0(index);
            if (record != 0) {
                if (record->text == 0x37A && D_00148C2C->mode == 2)
                    D_00244438.text = func_0F1378(0x379);
                else
                    D_00244438.text = func_0F1378(record->text);
            }
        }
        if (D_00159380 != entry || D_0015926C != part) {
            func_08BD90(&D_00244438);
            D_0015926C = part;
            D_00159380 = entry;
        }
        if (func_0BAC98(&D_00244358) == 0)
            func_08BDC8(&D_00244438);
    }
    if (D_00159270 != 1.0f)
        func_0899F0(scissor);
    func_08EFD0(0x22F, &line, 0.0f);
    func_08B058(func_088F48(&line), line.bottom, func_0F1378(0x1F5));
    func_0BA410(&D_00244358);
    func_089970();
    if (D_00159270 != 1.0f)
        func_0899F0(scissor);
    available = &D_00159268;
    func_08EFD0(0x220, &line, 0.0f);
    func_08DE18(7, &line, 0xFFFFFFFF);
    if (D_00148C2C->money >= D_00159264)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_089568(color);
    func_08EFD0(0x223, &line, 0.0f);
    sprintf(text, D_00168C80, func_0F1378(0x1F4), D_00148C2C->money);
    func_08B768(line.right, line.bottom, text);
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x221, &line, 0.0f);
    if (entry != 0) {
        func_01E9D8(entry->item, -1);
        if (*available != 0) {
            func_089578(0);
            func_08EFD0(0x225, &scratch.box.name, 0.0f);
            func_089578(1);
            func_08EFD0(0x22A, &scratch.box.marker, 0.0f);
            func_0F3020(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0015926A != 0) {
            if (D_00159260 != 0) {
                func_08A188(line.left, line.bottom, func_0F1378(0x1CB));
            } else {
                func_08A188(line.left, line.bottom, func_0F1378(0x1B7));
                func_089568(0xFF6060D0);
                func_08A188(line.left + 0x12, line.bottom, func_0F1378(0x1CC));
                func_089568(0xFFFFFFFF);
            }
        } else {
            func_08A188(line.left, line.bottom, func_0F1378(0x1B7));
            func_089568(0xFF6060D0);
            func_08A188(line.left + 0x12, line.bottom, func_0F1378(0x1CC));
            func_089568(0xFFFFFFFF);
        }
    }
    func_08EFD0(0x21E, &line, 0.0f);
    func_08B768(line.right, line.bottom, func_0F1378(0x1BD));
    func_089970();
}
