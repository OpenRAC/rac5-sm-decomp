/* RAC5 role
 * Symbol: func_0D1B70
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_0021CC64 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D9BB8 draws the menu D_00347998, func_0D9008 returns its
 *   selected entry, func_024908 gives the item record, func_130878 returns
 *   localized text and func_0AE488 the layout rectangles. The page that fills
 *   the same menu sets D_0021CC68 when an item can be bought and D_0021CC6A
 *   when the money is enough; the role of D_0021CC60 is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D1B70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D1B70 */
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

extern Menu D_00347998;
extern TextBox D_00347A78;
extern Game *D_0020C62C;
extern float D_0021CC70;
extern Entry *D_0021CD80;
extern int D_0021CC6C;
extern unsigned int D_0021CC64;
extern unsigned char D_0021CC68;
extern unsigned char D_0021CC6A;
extern unsigned char D_0021CC60;
extern char D_0022D400[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A8A20(unsigned int color);
extern Entry *func_0D9008(Menu *menu);
extern int func_0AE3D8(unsigned int index, int enable);
extern void func_0AE828(int list, unsigned int color, float angle);
extern int func_0AE488(unsigned int id, Rect *out, float value);
extern char *func_130878(int key);
extern void func_130648(char *text, unsigned int length);
extern int func_0A8400(Rect *rect);
extern void func_0AA7C8(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0D1560(void);
extern ItemRecord *func_024908(unsigned int index);
extern void func_0AB248(TextBox *box);
extern void func_0AB280(TextBox *box);
extern int func_0DA440(Menu *menu);
extern void func_0A8EA8(unsigned short *values);
extern void func_0AA510(short x, short y, char *text);
extern void func_0D9BB8(Menu *menu);
extern void func_0A8E28(void);
extern void func_0AD2D0(int icon, Rect *rect, unsigned int color);
extern void func_0AAC20(short x, short y, char *text);
extern char *func_024540(unsigned int item, int slot);
extern void func_0A8A30(unsigned char value);
extern int func_132520(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A9640(short x, short y, char *text);

void func_0D1B70(void)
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
    func_0A8A20(0xFFFFFFFF);
    entry = func_0D9008(&D_00347998);
    func_0AE3D8(0x559, 0);
    func_0AE3D8(0x55A, 0);
    func_0AE828(0x39, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0AE488(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_130878(0x20F), 0xFF);
        func_130648(scratch.text, 0x20);
        func_0AA7C8(func_0A8400(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_0021CC70 == 1.0f && entry != 0) {
        part = D_00347998.part;
        index = func_0D1560();
        if (index != 0) {
            record = func_024908(index);
            if (record != 0) {
                if (record->text == 0x37A && D_0020C62C->mode == 2)
                    D_00347A78.text = func_130878(0x379);
                else
                    D_00347A78.text = func_130878(record->text);
            }
        }
        if (D_0021CD80 != entry || D_0021CC6C != part) {
            func_0AB248(&D_00347A78);
            D_0021CC6C = part;
            D_0021CD80 = entry;
        }
        if (func_0DA440(&D_00347998) == 0)
            func_0AB280(&D_00347A78);
    }
    if (D_0021CC70 != 1.0f)
        func_0A8EA8(scissor);
    func_0AE488(0x22F, &line, 0.0f);
    func_0AA510(func_0A8400(&line), line.bottom, func_130878(0x1F5));
    func_0D9BB8(&D_00347998);
    func_0A8E28();
    if (D_0021CC70 != 1.0f)
        func_0A8EA8(scissor);
    available = &D_0021CC68;
    func_0AE488(0x220, &line, 0.0f);
    func_0AD2D0(7, &line, 0xFFFFFFFF);
    if (D_0020C62C->money >= D_0021CC64)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A8A20(color);
    func_0AE488(0x223, &line, 0.0f);
    sprintf(text, D_0022D400, func_130878(0x1F4), D_0020C62C->money);
    func_0AAC20(line.right, line.bottom, text);
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x221, &line, 0.0f);
    if (entry != 0) {
        func_024540(entry->item, -1);
        if (*available != 0) {
            func_0A8A30(0);
            func_0AE488(0x225, &scratch.box.name, 0.0f);
            func_0A8A30(1);
            func_0AE488(0x22A, &scratch.box.marker, 0.0f);
            func_132520(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0021CC6A != 0) {
            if (D_0021CC60 != 0) {
                func_0A9640(line.left, line.bottom, func_130878(0x1CB));
            } else {
                func_0A9640(line.left, line.bottom, func_130878(0x1B7));
                func_0A8A20(0xFF6060D0);
                func_0A9640(line.left + 0x12, line.bottom, func_130878(0x1CC));
                func_0A8A20(0xFFFFFFFF);
            }
        } else {
            func_0A9640(line.left, line.bottom, func_130878(0x1B7));
            func_0A8A20(0xFF6060D0);
            func_0A9640(line.left + 0x12, line.bottom, func_130878(0x1CC));
            func_0A8A20(0xFFFFFFFF);
        }
    }
    func_0AE488(0x21E, &line, 0.0f);
    func_0AAC20(line.right, line.bottom, func_130878(0x1BD));
    func_0A8E28();
}
