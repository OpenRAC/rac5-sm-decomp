/* RAC5 role
 * Symbol: func_0DCD30
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_0024D4A4 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0E4DA0 draws the menu D_0037BD98, func_0E41F0 returns its
 *   selected entry, func_0252B8 gives the item record, func_1439E8 returns
 *   localized text and func_0B9040 the layout rectangles. The page that fills
 *   the same menu sets D_0024D4A8 when an item can be bought and D_0024D4AA
 *   when the money is enough; the role of D_0024D4A0 is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DCD30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DCD30 */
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

extern Menu D_0037BD98;
extern TextBox D_0037BE78;
extern Game *D_0023CB2C;
extern float D_0024D4B0;
extern Entry *D_0024D5C0;
extern int D_0024D4AC;
extern unsigned int D_0024D4A4;
extern unsigned char D_0024D4A8;
extern unsigned char D_0024D4AA;
extern unsigned char D_0024D4A0;
extern char D_0025E180[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0B35D8(unsigned int color);
extern Entry *func_0E41F0(Menu *menu);
extern int func_0B8F90(unsigned int index, int enable);
extern void func_0B93E0(int list, unsigned int color, float angle);
extern int func_0B9040(unsigned int id, Rect *out, float value);
extern char *func_1439E8(int key);
extern void func_1437B8(char *text, unsigned int length);
extern int func_0B2F78(Rect *rect);
extern void func_0B5380(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0DC720(void);
extern ItemRecord *func_0252B8(unsigned int index);
extern void func_0B5E00(TextBox *box);
extern void func_0B5E38(TextBox *box);
extern int func_0E5628(Menu *menu);
extern void func_0B3A60(unsigned short *values);
extern void func_0B50C8(short x, short y, char *text);
extern void func_0E4DA0(Menu *menu);
extern void func_0B39E0(void);
extern void func_0B7E88(int icon, Rect *rect, unsigned int color);
extern void func_0B57D8(short x, short y, char *text);
extern char *func_024EF0(unsigned int item, int slot);
extern void func_0B35E8(unsigned char value);
extern int func_145690(unsigned int id, Rect *rect, unsigned int color);
extern void func_0B41F8(short x, short y, char *text);

void func_0DCD30(void)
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
    func_0B35D8(0xFFFFFFFF);
    entry = func_0E41F0(&D_0037BD98);
    func_0B8F90(0x559, 0);
    func_0B8F90(0x55A, 0);
    func_0B93E0(0x39, 0xFFFFFFFF, 0.0f);
    func_0B9040(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0B9040(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_1439E8(0x20F), 0xFF);
        func_1437B8(scratch.text, 0x20);
        func_0B5380(func_0B2F78(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_0024D4B0 == 1.0f && entry != 0) {
        part = D_0037BD98.part;
        index = func_0DC720();
        if (index != 0) {
            record = func_0252B8(index);
            if (record != 0) {
                if (record->text == 0x37A && D_0023CB2C->mode == 2)
                    D_0037BE78.text = func_1439E8(0x379);
                else
                    D_0037BE78.text = func_1439E8(record->text);
            }
        }
        if (D_0024D5C0 != entry || D_0024D4AC != part) {
            func_0B5E00(&D_0037BE78);
            D_0024D4AC = part;
            D_0024D5C0 = entry;
        }
        if (func_0E5628(&D_0037BD98) == 0)
            func_0B5E38(&D_0037BE78);
    }
    if (D_0024D4B0 != 1.0f)
        func_0B3A60(scissor);
    func_0B9040(0x22F, &line, 0.0f);
    func_0B50C8(func_0B2F78(&line), line.bottom, func_1439E8(0x1F5));
    func_0E4DA0(&D_0037BD98);
    func_0B39E0();
    if (D_0024D4B0 != 1.0f)
        func_0B3A60(scissor);
    available = &D_0024D4A8;
    func_0B9040(0x220, &line, 0.0f);
    func_0B7E88(7, &line, 0xFFFFFFFF);
    if (D_0023CB2C->money >= D_0024D4A4)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0B35D8(color);
    func_0B9040(0x223, &line, 0.0f);
    sprintf(text, D_0025E180, func_1439E8(0x1F4), D_0023CB2C->money);
    func_0B57D8(line.right, line.bottom, text);
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x221, &line, 0.0f);
    if (entry != 0) {
        func_024EF0(entry->item, -1);
        if (*available != 0) {
            func_0B35E8(0);
            func_0B9040(0x225, &scratch.box.name, 0.0f);
            func_0B35E8(1);
            func_0B9040(0x22A, &scratch.box.marker, 0.0f);
            func_145690(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0024D4AA != 0) {
            if (D_0024D4A0 != 0) {
                func_0B41F8(line.left, line.bottom, func_1439E8(0x1CB));
            } else {
                func_0B41F8(line.left, line.bottom, func_1439E8(0x1B7));
                func_0B35D8(0xFF6060D0);
                func_0B41F8(line.left + 0x12, line.bottom, func_1439E8(0x1CC));
                func_0B35D8(0xFFFFFFFF);
            }
        } else {
            func_0B41F8(line.left, line.bottom, func_1439E8(0x1B7));
            func_0B35D8(0xFF6060D0);
            func_0B41F8(line.left + 0x12, line.bottom, func_1439E8(0x1CC));
            func_0B35D8(0xFFFFFFFF);
        }
    }
    func_0B9040(0x21E, &line, 0.0f);
    func_0B57D8(line.right, line.bottom, func_1439E8(0x1BD));
    func_0B39E0();
}
