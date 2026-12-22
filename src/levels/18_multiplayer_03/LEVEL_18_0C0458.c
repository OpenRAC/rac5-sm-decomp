/* RAC5 role
 * Symbol: func_0C0458
 * Name: DrawWeaponModPage
 * Kind: inferred
 * Subsystem: Vendor menu / Weapon mods
 * Confidence: medium
 * Behavior: Draws one page of the vendor menu: a title when no entry is
 *   selected, the text box of the selected item, the menu ring, the money held
 *   against the price, and the choice lines of the selected entry. The money
 *   line is red when D_001B3914 is more than the money held. The text box is
 *   rebuilt when the selected entry or part changes.
 * Evidence: func_0C84A0 draws the menu D_0027AF18, func_0C78F0 returns its
 *   selected entry, func_021A48 gives the item record, func_10DFE0 returns
 *   localized text and func_09BE08 the layout rectangles. The page that fills
 *   the same menu sets D_001B3918 when an item can be bought and D_001B391A
 *   when the money is enough; the role of D_001B3910 is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C0458; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C0458 */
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

extern Menu D_0027AF18;
extern TextBox D_0027AFF8;
extern Game *D_001A2F34;
extern float D_001B3920;
extern Entry *D_001B3A30;
extern int D_001B391C;
extern unsigned int D_001B3914;
extern unsigned char D_001B3918;
extern unsigned char D_001B391A;
extern unsigned char D_001B3910;
extern char D_001CA940[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_096370(unsigned int color);
extern Entry *func_0C78F0(Menu *menu);
extern int func_09BD58(unsigned int index, int enable);
extern void func_09C1A8(int list, unsigned int color, float angle);
extern int func_09BE08(unsigned int id, Rect *out, float value);
extern char *func_10DFE0(int key);
extern void func_10DDB0(char *text, unsigned int length);
extern int func_095D20(Rect *rect);
extern void func_098148(short x, short y, char *text, float scale_x, float scale_y);
extern unsigned int func_0BFE48(void);
extern ItemRecord *func_021A48(unsigned int index);
extern void func_098BC8(TextBox *box);
extern void func_098C00(TextBox *box);
extern int func_0C8D28(Menu *menu);
extern void func_096828(unsigned short *values);
extern void func_097E90(short x, short y, char *text);
extern void func_0C84A0(Menu *menu);
extern void func_0967A8(void);
extern void func_09AC50(int icon, Rect *rect, unsigned int color);
extern void func_0985A0(short x, short y, char *text);
extern char *func_021758(unsigned int item, int slot);
extern void func_096380(unsigned char value);
extern int func_10FB78(unsigned int id, Rect *rect, unsigned int color);
extern void func_096FC0(short x, short y, char *text);

void func_0C0458(void)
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
    func_096370(0xFFFFFFFF);
    entry = func_0C78F0(&D_0027AF18);
    func_09BD58(0x559, 0);
    func_09BD58(0x55A, 0);
    func_09C1A8(0x39, 0xFFFFFFFF, 0.0f);
    func_09BE08(0x221, &line, 0.0f);
    if (entry == 0) {
        func_09BE08(0x22E, &line, 0.0f);
        strncpy(scratch.text, func_10DFE0(0x20F), 0xFF);
        func_10DDB0(scratch.text, 0x20);
        func_098148(func_095D20(&line), line.bottom, scratch.text, 1.2f, 1.2f);
    }
    if (D_001B3920 == 1.0f && entry != 0) {
        part = D_0027AF18.part;
        index = func_0BFE48();
        if (index != 0) {
            record = func_021A48(index);
            if (record != 0) {
                if (record->text == 0x37A && D_001A2F34->mode == 2)
                    D_0027AFF8.text = func_10DFE0(0x379);
                else
                    D_0027AFF8.text = func_10DFE0(record->text);
            }
        }
        if (D_001B3A30 != entry || D_001B391C != part) {
            func_098BC8(&D_0027AFF8);
            D_001B391C = part;
            D_001B3A30 = entry;
        }
        if (func_0C8D28(&D_0027AF18) == 0)
            func_098C00(&D_0027AFF8);
    }
    if (D_001B3920 != 1.0f)
        func_096828(scissor);
    func_09BE08(0x22F, &line, 0.0f);
    func_097E90(func_095D20(&line), line.bottom, func_10DFE0(0x1F5));
    func_0C84A0(&D_0027AF18);
    func_0967A8();
    if (D_001B3920 != 1.0f)
        func_096828(scissor);
    available = &D_001B3918;
    func_09BE08(0x220, &line, 0.0f);
    func_09AC50(7, &line, 0xFFFFFFFF);
    if (D_001A2F34->money >= D_001B3914)
        color = 0xFFFFFFFF;
    else
        color = 0xFF6060D0;
    func_096370(color);
    func_09BE08(0x223, &line, 0.0f);
    sprintf(text, D_001CA940, func_10DFE0(0x1F4), D_001A2F34->money);
    func_0985A0(line.right, line.bottom, text);
    func_096370(0xFFFFFFFF);
    func_09BE08(0x221, &line, 0.0f);
    if (entry != 0) {
        func_021758(entry->item, -1);
        if (*available != 0) {
            func_096380(0);
            func_09BE08(0x225, &scratch.box.name, 0.0f);
            func_096380(1);
            func_09BE08(0x22A, &scratch.box.marker, 0.0f);
            func_10FB78(0, &scratch.box.marker, 0xFFFFFFFF);
        }
        if (*available != 0 && D_001B391A != 0) {
            if (D_001B3910 != 0) {
                func_096FC0(line.left, line.bottom, func_10DFE0(0x1CB));
            } else {
                func_096FC0(line.left, line.bottom, func_10DFE0(0x1B7));
                func_096370(0xFF6060D0);
                func_096FC0(line.left + 0x12, line.bottom, func_10DFE0(0x1CC));
                func_096370(0xFFFFFFFF);
            }
        } else {
            func_096FC0(line.left, line.bottom, func_10DFE0(0x1B7));
            func_096370(0xFF6060D0);
            func_096FC0(line.left + 0x12, line.bottom, func_10DFE0(0x1CC));
            func_096370(0xFFFFFFFF);
        }
    }
    func_09BE08(0x21E, &line, 0.0f);
    func_0985A0(line.right, line.bottom, func_10DFE0(0x1BD));
    func_0967A8();
}
