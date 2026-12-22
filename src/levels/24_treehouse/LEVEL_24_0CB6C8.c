/* RAC5 role
 * Symbol: func_0CB6C8
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001D5264 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D3738 draws the menu D_002F89D8, func_0D2B88 returns its
 *   selected entry, func_022810 gives the item record, func_127FB0 returns
 *   localized text and func_0A7F80 the layout rectangles. The page that fills
 *   the same menu sets D_001D5268 when an item can be bought and D_001D526A
 *   when the money is enough; the role of D_001D5260 is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CB6C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CB6C8 */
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

extern Menu D_002F89D8;
extern TextBox D_002F8AB8;
extern Game *D_001C4C2C;
extern float D_001D5270;
extern Entry *D_001D5380;
extern int D_001D526C;
extern unsigned int D_001D5264;
extern unsigned char D_001D5268;
extern unsigned char D_001D526A;
extern unsigned char D_001D5260;
extern char D_001E5280[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A2518(unsigned int color);
extern Entry *func_0D2B88(Menu *menu);
extern int func_0A7ED0(unsigned int index, int enable);
extern void func_0A8320(int list, unsigned int color, float angle);
extern int func_0A7F80(unsigned int id, Rect *out, float value);
extern char *func_127FB0(int key);
extern void func_127D80(char *text, unsigned int length);
extern int func_0A1EF8(Rect *rect);
extern void func_0A42C0(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0CB0B8(void);
extern ItemRecord *func_022810(unsigned int index);
extern void func_0A4D40(TextBox *box);
extern void func_0A4D78(TextBox *box);
extern int func_0D3FC0(Menu *menu);
extern void func_0A29A0(unsigned short *values);
extern void func_0A4008(short x, short y, char *text);
extern void func_0D3738(Menu *menu);
extern void func_0A2920(void);
extern void func_0A6DC8(int icon, Rect *rect, unsigned int color);
extern void func_0A4718(short x, short y, char *text);
extern char *func_022448(unsigned int item, int slot);
extern void func_0A2528(unsigned char value);
extern int func_129C58(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A3138(short x, short y, char *text);

void func_0CB6C8(void)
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
    func_0A2518(0xFFFFFFFF);
    entry = func_0D2B88(&D_002F89D8);
    func_0A7ED0(0x559, 0);
    func_0A7ED0(0x55A, 0);
    func_0A8320(0x39, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0A7F80(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_127FB0(0x20F), 0xFF);
        func_127D80(scratch.text, 0x20);
        func_0A42C0(func_0A1EF8(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001D5270 == 1.0f && entry != 0) {
        part = D_002F89D8.part;
        index = func_0CB0B8();
        if (index != 0) {
            record = func_022810(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001C4C2C->mode == 2)
                    D_002F8AB8.text = func_127FB0(0x379);
                else
                    D_002F8AB8.text = func_127FB0(record->text);
            }
        }
        if (D_001D5380 != entry || D_001D526C != part) {
            func_0A4D40(&D_002F8AB8);
            D_001D526C = part;
            D_001D5380 = entry;
        }
        if (func_0D3FC0(&D_002F89D8) == 0)
            func_0A4D78(&D_002F8AB8);
    }
    if (D_001D5270 != 1.0f)
        func_0A29A0(scissor);
    func_0A7F80(0x22F, &line, 0.0f);
    func_0A4008(func_0A1EF8(&line), line.bottom, func_127FB0(0x1F5));
    func_0D3738(&D_002F89D8);
    func_0A2920();
    if (D_001D5270 != 1.0f)
        func_0A29A0(scissor);
    available = &D_001D5268;
    func_0A7F80(0x220, &line, 0.0f);
    func_0A6DC8(7, &line, 0xFFFFFFFF);
    if (D_001C4C2C->money >= D_001D5264)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A2518(color);
    func_0A7F80(0x223, &line, 0.0f);
    sprintf(text, D_001E5280, func_127FB0(0x1F4), D_001C4C2C->money);
    func_0A4718(line.right, line.bottom, text);
    func_0A2518(0xFFFFFFFF);
    func_0A7F80(0x221, &line, 0.0f);
    if (entry != 0) {
        func_022448(entry->item, -1);
        if (*available != 0) {
            func_0A2528(0);
            func_0A7F80(0x225, &scratch.box.name, 0.0f);
            func_0A2528(1);
            func_0A7F80(0x22A, &scratch.box.marker, 0.0f);
            func_129C58(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001D526A != 0) {
            if (D_001D5260 != 0) {
                func_0A3138(line.left, line.bottom, func_127FB0(0x1CB));
            } else {
                func_0A3138(line.left, line.bottom, func_127FB0(0x1B7));
                func_0A2518(0xFF6060D0);
                func_0A3138(line.left + 0x12, line.bottom, func_127FB0(0x1CC));
                func_0A2518(0xFFFFFFFF);
            }
        } else {
            func_0A3138(line.left, line.bottom, func_127FB0(0x1B7));
            func_0A2518(0xFF6060D0);
            func_0A3138(line.left + 0x12, line.bottom, func_127FB0(0x1CC));
            func_0A2518(0xFFFFFFFF);
        }
    }
    func_0A7F80(0x21E, &line, 0.0f);
    func_0A4718(line.right, line.bottom, func_127FB0(0x1BD));
    func_0A2920();
}
