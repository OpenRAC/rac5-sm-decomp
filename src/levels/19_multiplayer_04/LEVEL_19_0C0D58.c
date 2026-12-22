/* RAC5 role
 * Symbol: func_0C0D58
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001B3614 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0C8DA0 draws the menu D_0027AD18, func_0C81F0 returns its
 *   selected entry, func_022040 gives the item record, func_10F9D0 returns
 *   localized text and func_09C688 the layout rectangles. The page that fills
 *   the same menu sets D_001B3618 when an item can be bought and D_001B361A
 *   when the money is enough; the role of D_001B3610 is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C0D58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C0D58 */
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

extern Menu D_0027AD18;
extern TextBox D_0027ADF8;
extern Game *D_001A2C34;
extern float D_001B3620;
extern Entry *D_001B3730;
extern int D_001B361C;
extern unsigned int D_001B3614;
extern unsigned char D_001B3618;
extern unsigned char D_001B361A;
extern unsigned char D_001B3610;
extern char D_001CA5C0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_096BF0(unsigned int color);
extern Entry *func_0C81F0(Menu *menu);
extern int func_09C5D8(unsigned int index, int enable);
extern void func_09CA28(int list, unsigned int color, float angle);
extern int func_09C688(unsigned int id, Rect *out, float value);
extern char *func_10F9D0(int key);
extern void func_10F7A0(char *text, unsigned int length);
extern int func_0965A0(Rect *rect);
extern void func_0989C8(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0C0748(void);
extern ItemRecord *func_022040(unsigned int index);
extern void func_099448(TextBox *box);
extern void func_099480(TextBox *box);
extern int func_0C9628(Menu *menu);
extern void func_0970A8(unsigned short *values);
extern void func_098710(short x, short y, char *text);
extern void func_0C8DA0(Menu *menu);
extern void func_097028(void);
extern void func_09B4D0(int icon, Rect *rect, unsigned int color);
extern void func_098E20(short x, short y, char *text);
extern char *func_021D50(unsigned int item, int slot);
extern void func_096C00(unsigned char value);
extern int func_111568(unsigned int id, Rect *rect, unsigned int color);
extern void func_097840(short x, short y, char *text);

void func_0C0D58(void)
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
    func_096BF0(0xFFFFFFFF);
    entry = func_0C81F0(&D_0027AD18);
    func_09C5D8(0x559, 0);
    func_09C5D8(0x55A, 0);
    func_09CA28(0x39, 0xFFFFFFFF, 0.0f);
    func_09C688(0x221, &line, 0.0f);
    if (entry == 0) {
        func_09C688(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_10F9D0(0x20F), 0xFF);
        func_10F7A0(scratch.text, 0x20);
        func_0989C8(func_0965A0(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001B3620 == 1.0f && entry != 0) {
        part = D_0027AD18.part;
        index = func_0C0748();
        if (index != 0) {
            record = func_022040(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001A2C34->mode == 2)
                    D_0027ADF8.text = func_10F9D0(0x379);
                else
                    D_0027ADF8.text = func_10F9D0(record->text);
            }
        }
        if (D_001B3730 != entry || D_001B361C != part) {
            func_099448(&D_0027ADF8);
            D_001B361C = part;
            D_001B3730 = entry;
        }
        if (func_0C9628(&D_0027AD18) == 0)
            func_099480(&D_0027ADF8);
    }
    if (D_001B3620 != 1.0f)
        func_0970A8(scissor);
    func_09C688(0x22F, &line, 0.0f);
    func_098710(func_0965A0(&line), line.bottom, func_10F9D0(0x1F5));
    func_0C8DA0(&D_0027AD18);
    func_097028();
    if (D_001B3620 != 1.0f)
        func_0970A8(scissor);
    available = &D_001B3618;
    func_09C688(0x220, &line, 0.0f);
    func_09B4D0(7, &line, 0xFFFFFFFF);
    if (D_001A2C34->money >= D_001B3614)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_096BF0(color);
    func_09C688(0x223, &line, 0.0f);
    sprintf(text, D_001CA5C0, func_10F9D0(0x1F4), D_001A2C34->money);
    func_098E20(line.right, line.bottom, text);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x221, &line, 0.0f);
    if (entry != 0) {
        func_021D50(entry->item, -1);
        if (*available != 0) {
            func_096C00(0);
            func_09C688(0x225, &scratch.box.name, 0.0f);
            func_096C00(1);
            func_09C688(0x22A, &scratch.box.marker, 0.0f);
            func_111568(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001B361A != 0) {
            if (D_001B3610 != 0) {
                func_097840(line.left, line.bottom, func_10F9D0(0x1CB));
            } else {
                func_097840(line.left, line.bottom, func_10F9D0(0x1B7));
                func_096BF0(0xFF6060D0);
                func_097840(line.left + 0x12, line.bottom, func_10F9D0(0x1CC));
                func_096BF0(0xFFFFFFFF);
            }
        } else {
            func_097840(line.left, line.bottom, func_10F9D0(0x1B7));
            func_096BF0(0xFF6060D0);
            func_097840(line.left + 0x12, line.bottom, func_10F9D0(0x1CC));
            func_096BF0(0xFFFFFFFF);
        }
    }
    func_09C688(0x21E, &line, 0.0f);
    func_098E20(line.right, line.bottom, func_10F9D0(0x1BD));
    func_097028();
}
