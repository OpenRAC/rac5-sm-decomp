/* RAC5 role
 * Symbol: func_0CC688
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001F34E4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D46D0 draws the menu D_00319898, func_0D3B20 returns its
 *   selected entry, func_023140 gives the item record, func_128B80 returns
 *   localized text and func_0A8ED8 the layout rectangles. The page that fills
 *   the same menu sets D_001F34E8 when an item can be bought and D_001F34EA
 *   when the money is enough; the role of D_001F34E0 is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CC688; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CC688 */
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

extern Menu D_00319898;
extern TextBox D_00319978;
extern Game *D_001E2EAC;
extern float D_001F34F0;
extern Entry *D_001F3600;
extern int D_001F34EC;
extern unsigned int D_001F34E4;
extern unsigned char D_001F34E8;
extern unsigned char D_001F34EA;
extern unsigned char D_001F34E0;
extern char D_00203380[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A3470(unsigned int color);
extern Entry *func_0D3B20(Menu *menu);
extern int func_0A8E28(unsigned int index, int enable);
extern void func_0A9278(int list, unsigned int color, float angle);
extern int func_0A8ED8(unsigned int id, Rect *out, float value);
extern char *func_128B80(int key);
extern void func_128950(char *text, unsigned int length);
extern int func_0A2E50(Rect *rect);
extern void func_0A5218(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0CC078(void);
extern ItemRecord *func_023140(unsigned int index);
extern void func_0A5C98(TextBox *box);
extern void func_0A5CD0(TextBox *box);
extern int func_0D4F58(Menu *menu);
extern void func_0A38F8(unsigned short *values);
extern void func_0A4F60(short x, short y, char *text);
extern void func_0D46D0(Menu *menu);
extern void func_0A3878(void);
extern void func_0A7D20(int icon, Rect *rect, unsigned int color);
extern void func_0A5670(short x, short y, char *text);
extern char *func_022D78(unsigned int item, int slot);
extern void func_0A3480(unsigned char value);
extern int func_12A828(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A4090(short x, short y, char *text);

void func_0CC688(void)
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
    func_0A3470(0xFFFFFFFF);
    entry = func_0D3B20(&D_00319898);
    func_0A8E28(0x559, 0);
    func_0A8E28(0x55A, 0);
    func_0A9278(0x39, 0xFFFFFFFF, 0.0f);
    func_0A8ED8(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0A8ED8(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_128B80(0x20F), 0xFF);
        func_128950(scratch.text, 0x20);
        func_0A5218(func_0A2E50(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001F34F0 == 1.0f && entry != 0) {
        part = D_00319898.part;
        index = func_0CC078();
        if (index != 0) {
            record = func_023140(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001E2EAC->mode == 2)
                    D_00319978.text = func_128B80(0x379);
                else
                    D_00319978.text = func_128B80(record->text);
            }
        }
        if (D_001F3600 != entry || D_001F34EC != part) {
            func_0A5C98(&D_00319978);
            D_001F34EC = part;
            D_001F3600 = entry;
        }
        if (func_0D4F58(&D_00319898) == 0)
            func_0A5CD0(&D_00319978);
    }
    if (D_001F34F0 != 1.0f)
        func_0A38F8(scissor);
    func_0A8ED8(0x22F, &line, 0.0f);
    func_0A4F60(func_0A2E50(&line), line.bottom, func_128B80(0x1F5));
    func_0D46D0(&D_00319898);
    func_0A3878();
    if (D_001F34F0 != 1.0f)
        func_0A38F8(scissor);
    available = &D_001F34E8;
    func_0A8ED8(0x220, &line, 0.0f);
    func_0A7D20(7, &line, 0xFFFFFFFF);
    if (D_001E2EAC->money >= D_001F34E4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A3470(color);
    func_0A8ED8(0x223, &line, 0.0f);
    sprintf(text, D_00203380, func_128B80(0x1F4), D_001E2EAC->money);
    func_0A5670(line.right, line.bottom, text);
    func_0A3470(0xFFFFFFFF);
    func_0A8ED8(0x221, &line, 0.0f);
    if (entry != 0) {
        func_022D78(entry->item, -1);
        if (*available != 0) {
            func_0A3480(0);
            func_0A8ED8(0x225, &scratch.box.name, 0.0f);
            func_0A3480(1);
            func_0A8ED8(0x22A, &scratch.box.marker, 0.0f);
            func_12A828(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001F34EA != 0) {
            if (D_001F34E0 != 0) {
                func_0A4090(line.left, line.bottom, func_128B80(0x1CB));
            } else {
                func_0A4090(line.left, line.bottom, func_128B80(0x1B7));
                func_0A3470(0xFF6060D0);
                func_0A4090(line.left + 0x12, line.bottom, func_128B80(0x1CC));
                func_0A3470(0xFFFFFFFF);
            }
        } else {
            func_0A4090(line.left, line.bottom, func_128B80(0x1B7));
            func_0A3470(0xFF6060D0);
            func_0A4090(line.left + 0x12, line.bottom, func_128B80(0x1CC));
            func_0A3470(0xFFFFFFFF);
        }
    }
    func_0A8ED8(0x21E, &line, 0.0f);
    func_0A5670(line.right, line.bottom, func_128B80(0x1BD));
    func_0A3878();
}
