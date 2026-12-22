/* RAC5 role
 * Symbol: func_0C02C8
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_00163964 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0C8310 draws the menu D_002826D8, func_0C7760 returns its
 *   selected entry, func_01F870 gives the item record, func_109980 returns
 *   localized text and func_09CD18 the layout rectangles. The page that fills
 *   the same menu sets D_00163968 when an item can be bought and D_0016396A
 *   when the money is enough; the role of D_00163960 is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C02C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C02C8 */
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

extern Menu D_002826D8;
extern TextBox D_002827B8;
extern Game *D_0015332C;
extern float D_00163970;
extern Entry *D_00163A80;
extern int D_0016396C;
extern unsigned int D_00163964;
extern unsigned char D_00163968;
extern unsigned char D_0016396A;
extern unsigned char D_00163960;
extern char D_00171980[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0972B0(unsigned int color);
extern Entry *func_0C7760(Menu *menu);
extern int func_09CC68(unsigned int index, int enable);
extern void func_09D0B8(int list, unsigned int color, float angle);
extern int func_09CD18(unsigned int id, Rect *out, float value);
extern char *func_109980(int key);
extern void func_109750(char *text, unsigned int length);
extern int func_096C90(Rect *rect);
extern void func_099058(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0BFCB8(void);
extern ItemRecord *func_01F870(unsigned int index);
extern void func_099AD8(TextBox *box);
extern void func_099B10(TextBox *box);
extern int func_0C8B98(Menu *menu);
extern void func_097738(unsigned short *values);
extern void func_098DA0(short x, short y, char *text);
extern void func_0C8310(Menu *menu);
extern void func_0976B8(void);
extern void func_09BB60(int icon, Rect *rect, unsigned int color);
extern void func_0994B0(short x, short y, char *text);
extern char *func_01F4A8(unsigned int item, int slot);
extern void func_0972C0(unsigned char value);
extern int func_10B628(unsigned int id, Rect *rect, unsigned int color);
extern void func_097ED0(short x, short y, char *text);

void func_0C02C8(void)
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
    func_0972B0(0xFFFFFFFF);
    entry = func_0C7760(&D_002826D8);
    func_09CC68(0x559, 0);
    func_09CC68(0x55A, 0);
    func_09D0B8(0x39, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x221, &line, 0.0f);
    if (entry == 0) {
        func_09CD18(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_109980(0x20F), 0xFF);
        func_109750(scratch.text, 0x20);
        func_099058(func_096C90(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_00163970 == 1.0f && entry != 0) {
        part = D_002826D8.part;
        index = func_0BFCB8();
        if (index != 0) {
            record = func_01F870(index);
            if (record != 0) {
                if (record->text == 0x37A && D_0015332C->mode == 2)
                    D_002827B8.text = func_109980(0x379);
                else
                    D_002827B8.text = func_109980(record->text);
            }
        }
        if (D_00163A80 != entry || D_0016396C != part) {
            func_099AD8(&D_002827B8);
            D_0016396C = part;
            D_00163A80 = entry;
        }
        if (func_0C8B98(&D_002826D8) == 0)
            func_099B10(&D_002827B8);
    }
    if (D_00163970 != 1.0f)
        func_097738(scissor);
    func_09CD18(0x22F, &line, 0.0f);
    func_098DA0(func_096C90(&line), line.bottom, func_109980(0x1F5));
    func_0C8310(&D_002826D8);
    func_0976B8();
    if (D_00163970 != 1.0f)
        func_097738(scissor);
    available = &D_00163968;
    func_09CD18(0x220, &line, 0.0f);
    func_09BB60(7, &line, 0xFFFFFFFF);
    if (D_0015332C->money >= D_00163964)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_0972B0(color);
    func_09CD18(0x223, &line, 0.0f);
    sprintf(text, D_00171980, func_109980(0x1F4), D_0015332C->money);
    func_0994B0(line.right, line.bottom, text);
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x221, &line, 0.0f);
    if (entry != 0) {
        func_01F4A8(entry->item, -1);
        if (*available != 0) {
            func_0972C0(0);
            func_09CD18(0x225, &scratch.box.name, 0.0f);
            func_0972C0(1);
            func_09CD18(0x22A, &scratch.box.marker, 0.0f);
            func_10B628(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_0016396A != 0) {
            if (D_00163960 != 0) {
                func_097ED0(line.left, line.bottom, func_109980(0x1CB));
            } else {
                func_097ED0(line.left, line.bottom, func_109980(0x1B7));
                func_0972B0(0xFF6060D0);
                func_097ED0(line.left + 0x12, line.bottom, func_109980(0x1CC));
                func_0972B0(0xFFFFFFFF);
            }
        } else {
            func_097ED0(line.left, line.bottom, func_109980(0x1B7));
            func_0972B0(0xFF6060D0);
            func_097ED0(line.left + 0x12, line.bottom, func_109980(0x1CC));
            func_0972B0(0xFFFFFFFF);
        }
    }
    func_09CD18(0x21E, &line, 0.0f);
    func_0994B0(line.right, line.bottom, func_109980(0x1BD));
    func_0976B8();
}
