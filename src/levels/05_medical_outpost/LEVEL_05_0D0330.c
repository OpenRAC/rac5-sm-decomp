/* RAC5 role
 * Symbol: func_0D0330
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001F3964 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0D8378 draws the menu D_003189D8, func_0D77C8 returns its
 *   selected entry, func_0239D0 gives the item record, func_12DE28 returns
 *   localized text and func_0ACCC8 the layout rectangles. The page that fills
 *   the same menu sets D_001F3968 when an item can be bought and D_001F396A
 *   when the money is enough; the role of D_001F3960 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D0330; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D0330 */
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

extern Menu D_003189D8;
extern TextBox D_00318AB8;
extern Game *D_001E332C;
extern float D_001F3970;
extern Entry *D_001F3A80;
extern int D_001F396C;
extern unsigned int D_001F3964;
extern unsigned char D_001F3968;
extern unsigned char D_001F396A;
extern unsigned char D_001F3960;
extern char D_00203400[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A7260(unsigned int color);
extern Entry *func_0D77C8(Menu *menu);
extern int func_0ACC18(unsigned int index, int enable);
extern void func_0AD068(int list, unsigned int color, float angle);
extern int func_0ACCC8(unsigned int id, Rect *out, float value);
extern char *func_12DE28(int key);
extern void func_12DBF8(char *text, unsigned int length);
extern int func_0A6C40(Rect *rect);
extern void func_0A9008(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0CFD20(void);
extern ItemRecord *func_0239D0(unsigned int index);
extern void func_0A9A88(TextBox *box);
extern void func_0A9AC0(TextBox *box);
extern int func_0D8C00(Menu *menu);
extern void func_0A76E8(unsigned short *values);
extern void func_0A8D50(short x, short y, char *text);
extern void func_0D8378(Menu *menu);
extern void func_0A7668(void);
extern void func_0ABB10(int icon, Rect *rect, unsigned int color);
extern void func_0A9460(short x, short y, char *text);
extern char *func_023608(unsigned int item, int slot);
extern void func_0A7270(unsigned char value);
extern int func_12FAD0(unsigned int id, Rect *rect, unsigned int color);
extern void func_0A7E80(short x, short y, char *text);

void func_0D0330(void)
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
    func_0A7260(0xFFFFFFFF);
    entry = func_0D77C8(&D_003189D8);
    func_0ACC18(0x559, 0);
    func_0ACC18(0x55A, 0);
    func_0AD068(0x39, 0xFFFFFFFF, 0.0f);
    func_0ACCC8(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0ACCC8(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_12DE28(0x20F), 0xFF);
        func_12DBF8(scratch.text, 0x20);
        func_0A9008(func_0A6C40(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001F3970 == 1.0f && entry != 0) {
        part = D_003189D8.part;
        index = func_0CFD20();
        if (index != 0) {
            record = func_0239D0(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001E332C->mode == 2)
                    D_00318AB8.text = func_12DE28(0x379);
                else
                    D_00318AB8.text = func_12DE28(record->text);
            }
        }
        if (D_001F3A80 != entry || D_001F396C != part) {
            func_0A9A88(&D_00318AB8);
            D_001F396C = part;
            D_001F3A80 = entry;
        }
        if (func_0D8C00(&D_003189D8) == 0)
            func_0A9AC0(&D_00318AB8);
    }
    if (D_001F3970 != 1.0f)
        func_0A76E8(scissor);
    func_0ACCC8(0x22F, &line, 0.0f);
    func_0A8D50(func_0A6C40(&line), line.bottom, func_12DE28(0x1F5));
    func_0D8378(&D_003189D8);
    func_0A7668();
    if (D_001F3970 != 1.0f)
        func_0A76E8(scissor);
    available = &D_001F3968;
    func_0ACCC8(0x220, &line, 0.0f);
    func_0ABB10(7, &line, 0xFFFFFFFF);
    if (D_001E332C->money >= D_001F3964)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0A7260(color);
    func_0ACCC8(0x223, &line, 0.0f);
    sprintf(text, D_00203400, func_12DE28(0x1F4), D_001E332C->money);
    func_0A9460(line.right, line.bottom, text);
    func_0A7260(0xFFFFFFFF);
    func_0ACCC8(0x221, &line, 0.0f);
    if (entry != 0) {
        func_023608(entry->item, -1);
        if (*available != 0) {
            func_0A7270(0);
            func_0ACCC8(0x225, &scratch.box.name, 0.0f);
            func_0A7270(1);
            func_0ACCC8(0x22A, &scratch.box.marker, 0.0f);
            func_12FAD0(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001F396A != 0) {
            if (D_001F3960 != 0) {
                func_0A7E80(line.left, line.bottom, func_12DE28(0x1CB));
            } else {
                func_0A7E80(line.left, line.bottom, func_12DE28(0x1B7));
                func_0A7260(0xFF6060D0);
                func_0A7E80(line.left + 0x12, line.bottom, func_12DE28(0x1CC));
                func_0A7260(0xFFFFFFFF);
            }
        } else {
            func_0A7E80(line.left, line.bottom, func_12DE28(0x1B7));
            func_0A7260(0xFF6060D0);
            func_0A7E80(line.left + 0x12, line.bottom, func_12DE28(0x1CC));
            func_0A7260(0xFFFFFFFF);
        }
    }
    func_0ACCC8(0x21E, &line, 0.0f);
    func_0A9460(line.right, line.bottom, func_12DE28(0x1BD));
    func_0A7668();
}
