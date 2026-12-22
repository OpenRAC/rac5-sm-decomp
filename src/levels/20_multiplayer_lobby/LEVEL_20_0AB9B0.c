/* RAC5 role
 * Symbol: func_0AB9B0
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_00114B74 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0B39F8 draws the menu D_0019E3D8, func_0B2E48 returns its
 *   selected entry, func_01F100 gives the item record, func_0E2118 returns
 *   localized text and func_0874F0 the layout rectangles. The page that fills
 *   the same menu sets D_00114B78 when an item can be bought and D_00114B7A
 *   when the money is enough; the role of D_00114B70 is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AB9B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AB9B0 */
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

extern Menu D_0019E3D8;
extern TextBox D_0019E4B8;
extern Game *D_00104194;
extern float D_00114B80;
extern Entry *D_00114C90;
extern int D_00114B7C;
extern unsigned int D_00114B74;
extern unsigned char D_00114B78;
extern unsigned char D_00114B7A;
extern unsigned char D_00114B70;
extern char D_0012A440[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_081A58(unsigned int color);
extern Entry *func_0B2E48(Menu *menu);
extern int func_087440(unsigned int index, int enable);
extern void func_087890(int list, unsigned int color, float angle);
extern int func_0874F0(unsigned int id, Rect *out, float value);
extern char *func_0E2118(int key);
extern void func_0E1EE8(char *text, unsigned int length);
extern int func_081408(Rect *rect);
extern void func_083830(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0AB3A0(void);
extern ItemRecord *func_01F100(unsigned int index);
extern void func_0842B0(TextBox *box);
extern void func_0842E8(TextBox *box);
extern int func_0B4280(Menu *menu);
extern void func_081F10(unsigned short *values);
extern void func_083578(short x, short y, char *text);
extern void func_0B39F8(Menu *menu);
extern void func_081E90(void);
extern void func_086338(int icon, Rect *rect, unsigned int color);
extern void func_083C88(short x, short y, char *text);
extern char *func_01EE10(unsigned int item, int slot);
extern void func_081A68(unsigned char value);
extern int func_0E3CB0(unsigned int id, Rect *rect, unsigned int color);
extern void func_0826A8(short x, short y, char *text);

void func_0AB9B0(void)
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
    func_081A58(0xFFFFFFFF);
    entry = func_0B2E48(&D_0019E3D8);
    func_087440(0x559, 0);
    func_087440(0x55A, 0);
    func_087890(0x39, 0xFFFFFFFF, 0.0f);
    func_0874F0(0x221, &line, 0.0f);
    if (entry == 0) {
        func_0874F0(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_0E2118(0x20F), 0xFF);
        func_0E1EE8(scratch.text, 0x20);
        func_083830(func_081408(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_00114B80 == 1.0f && entry != 0) {
        part = D_0019E3D8.part;
        index = func_0AB3A0();
        if (index != 0) {
            record = func_01F100(index);
            if (record != 0) {
                if (record->text == 0x37A && D_00104194->mode == 2)
                    D_0019E4B8.text = func_0E2118(0x379);
                else
                    D_0019E4B8.text = func_0E2118(record->text);
            }
        }
        if (D_00114C90 != entry || D_00114B7C != part) {
            func_0842B0(&D_0019E4B8);
            D_00114B7C = part;
            D_00114C90 = entry;
        }
        if (func_0B4280(&D_0019E3D8) == 0)
            func_0842E8(&D_0019E4B8);
    }
    if (D_00114B80 != 1.0f)
        func_081F10(scissor);
    func_0874F0(0x22F, &line, 0.0f);
    func_083578(func_081408(&line), line.bottom, func_0E2118(0x1F5));
    func_0B39F8(&D_0019E3D8);
    func_081E90();
    if (D_00114B80 != 1.0f)
        func_081F10(scissor);
    available = &D_00114B78;
    func_0874F0(0x220, &line, 0.0f);
    func_086338(7, &line, 0xFFFFFFFF);
    if (D_00104194->money >= D_00114B74)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_081A58(color);
    func_0874F0(0x223, &line, 0.0f);
    sprintf(text, D_0012A440, func_0E2118(0x1F4), D_00104194->money);
    func_083C88(line.right, line.bottom, text);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x221, &line, 0.0f);
    if (entry != 0) {
        func_01EE10(entry->item, -1);
        if (*available != 0) {
            func_081A68(0);
            func_0874F0(0x225, &scratch.box.name, 0.0f);
            func_081A68(1);
            func_0874F0(0x22A, &scratch.box.marker, 0.0f);
            func_0E3CB0(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_00114B7A != 0) {
            if (D_00114B70 != 0) {
                func_0826A8(line.left, line.bottom, func_0E2118(0x1CB));
            } else {
                func_0826A8(line.left, line.bottom, func_0E2118(0x1B7));
                func_081A58(0xFF6060D0);
                func_0826A8(line.left + 0x12, line.bottom, func_0E2118(0x1CC));
                func_081A58(0xFFFFFFFF);
            }
        } else {
            func_0826A8(line.left, line.bottom, func_0E2118(0x1B7));
            func_081A58(0xFF6060D0);
            func_0826A8(line.left + 0x12, line.bottom, func_0E2118(0x1CC));
            func_081A58(0xFFFFFFFF);
        }
    }
    func_0874F0(0x21E, &line, 0.0f);
    func_083C88(line.right, line.bottom, func_0E2118(0x1BD));
    func_081E90();
}
