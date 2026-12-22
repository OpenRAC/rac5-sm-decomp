/* RAC5 role
 * Symbol: func_0C1480
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001B2494 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0C94C8 draws the menu D_0027AB98, func_0C8918 returns its
 *   selected entry, func_022400 gives the item record, func_10F330 returns
 *   localized text and func_09CDF8 the layout rectangles. The page that fills
 *   the same menu sets D_001B2498 when an item can be bought and D_001B249A
 *   when the money is enough; the role of D_001B2490 is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C1480; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C1480 */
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

extern Menu D_0027AB98;
extern TextBox D_0027AC78;
extern Game *D_001A1AB4;
extern float D_001B24A0;
extern Entry *D_001B25B0;
extern int D_001B249C;
extern unsigned int D_001B2494;
extern unsigned char D_001B2498;
extern unsigned char D_001B249A;
extern unsigned char D_001B2490;
extern char D_001C93C0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_097360(unsigned int color);
extern Entry *func_0C8918(Menu *menu);
extern int func_09CD48(unsigned int index, int enable);
extern void func_09D198(int list, unsigned int color, float angle);
extern int func_09CDF8(unsigned int id, Rect *out, float value);
extern char *func_10F330(int key);
extern void func_10F100(char *text, unsigned int length);
extern int func_096D10(Rect *rect);
extern void func_099138(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0C0E70(void);
extern ItemRecord *func_022400(unsigned int index);
extern void func_099BB8(TextBox *box);
extern void func_099BF0(TextBox *box);
extern int func_0C9D50(Menu *menu);
extern void func_097818(unsigned short *values);
extern void func_098E80(short x, short y, char *text);
extern void func_0C94C8(Menu *menu);
extern void func_097798(void);
extern void func_09BC40(int icon, Rect *rect, unsigned int color);
extern void func_099590(short x, short y, char *text);
extern char *func_022110(unsigned int item, int slot);
extern void func_097370(unsigned char value);
extern int func_110EC8(unsigned int id, Rect *rect, unsigned int color);
extern void func_097FB0(short x, short y, char *text);

void func_0C1480(void)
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
    func_097360(0xFFFFFFFF);
    entry = func_0C8918(&D_0027AB98);
    func_09CD48(0x559, 0);
    func_09CD48(0x55A, 0);
    func_09D198(0x39, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x221, &line, 0.0f);
    if (entry == 0) {
        func_09CDF8(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_10F330(0x20F), 0xFF);
        func_10F100(scratch.text, 0x20);
        func_099138(func_096D10(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001B24A0 == 1.0f && entry != 0) {
        part = D_0027AB98.part;
        index = func_0C0E70();
        if (index != 0) {
            record = func_022400(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001A1AB4->mode == 2)
                    D_0027AC78.text = func_10F330(0x379);
                else
                    D_0027AC78.text = func_10F330(record->text);
            }
        }
        if (D_001B25B0 != entry || D_001B249C != part) {
            func_099BB8(&D_0027AC78);
            D_001B249C = part;
            D_001B25B0 = entry;
        }
        if (func_0C9D50(&D_0027AB98) == 0)
            func_099BF0(&D_0027AC78);
    }
    if (D_001B24A0 != 1.0f)
        func_097818(scissor);
    func_09CDF8(0x22F, &line, 0.0f);
    func_098E80(func_096D10(&line), line.bottom, func_10F330(0x1F5));
    func_0C94C8(&D_0027AB98);
    func_097798();
    if (D_001B24A0 != 1.0f)
        func_097818(scissor);
    available = &D_001B2498;
    func_09CDF8(0x220, &line, 0.0f);
    func_09BC40(7, &line, 0xFFFFFFFF);
    if (D_001A1AB4->money >= D_001B2494)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_097360(color);
    func_09CDF8(0x223, &line, 0.0f);
    sprintf(text, D_001C93C0, func_10F330(0x1F4), D_001A1AB4->money);
    func_099590(line.right, line.bottom, text);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x221, &line, 0.0f);
    if (entry != 0) {
        func_022110(entry->item, -1);
        if (*available != 0) {
            func_097370(0);
            func_09CDF8(0x225, &scratch.box.name, 0.0f);
            func_097370(1);
            func_09CDF8(0x22A, &scratch.box.marker, 0.0f);
            func_110EC8(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001B249A != 0) {
            if (D_001B2490 != 0) {
                func_097FB0(line.left, line.bottom, func_10F330(0x1CB));
            } else {
                func_097FB0(line.left, line.bottom, func_10F330(0x1B7));
                func_097360(0xFF6060D0);
                func_097FB0(line.left + 0x12, line.bottom, func_10F330(0x1CC));
                func_097360(0xFFFFFFFF);
            }
        } else {
            func_097FB0(line.left, line.bottom, func_10F330(0x1B7));
            func_097360(0xFF6060D0);
            func_097FB0(line.left + 0x12, line.bottom, func_10F330(0x1CC));
            func_097360(0xFFFFFFFF);
        }
    }
    func_09CDF8(0x21E, &line, 0.0f);
    func_099590(line.right, line.bottom, func_10F330(0x1BD));
    func_097798();
}
