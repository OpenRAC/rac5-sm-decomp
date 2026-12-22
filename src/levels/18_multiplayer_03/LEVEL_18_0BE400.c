/* RAC5 role
 * Symbol: func_0BE400
 * Name: DrawVendorMenu
 * Kind: descriptive
 * Subsystem: Vendor / Menu
 * Confidence: high
 * Behavior: Draws the vendor menu page of the multiplayer levels. It draws
 *   the item list, clipped while the page still slides in, the turning model
 *   and the description box of the chosen entry once the page is in place, and
 *   restarts the scrolling of the description when the choice changes. It then
 *   draws the buy amount window over a darkened screen in the amount state,
 *   the price for one or several units, the money of the player in white or
 *   red depending on whether it is enough, the name of the item, weapon
 *   upgrade or armour, and the button captions for buying and leaving.
 * Evidence: Same behavior as LEVEL_01:0x0CFD30; func_0C6AC8 returns the
 *   selected entry of the list, func_021758 the item record with name and
 *   description text numbers, D_001A2F34 with offset 0x1C68 is the money of
 *   the player, and D_001B38D8 is the state of the page with 2 as the amount
 *   state.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BE400; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BE400 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int field_00;
    int kind;
    int field_08;
    int field_0C;
    int field_10;
    int item;
    int field_18;
} Entry;

typedef struct {
    char pad00[0x10];
    int name;
    int description;
} ItemInfo;

typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x4C - 0x18];
} TextBox;

typedef struct {
    char pad00[0x68];
} List;

typedef struct {
    char pad00[0x1C68];
    unsigned int money;
} Player;

typedef union {
    char text[0x100];
    Rect line;
} Scratch;

extern List D_0027ADA0;
extern TextBox D_0027AE08;
extern Entry *D_001B38E0;
extern Player *D_001A2F34;
extern float D_001B27CC;
extern float D_001B38DC;
extern int D_001B38D8;
extern unsigned int D_001B27C0;
extern unsigned int D_001B27C4;
extern unsigned char D_001B27BC;
extern unsigned char D_001B27C8;
extern unsigned char D_001B27CA;
extern char D_001CA8A0[];
extern char D_001E4410[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_096370(unsigned int color);
extern void func_096380(unsigned char value);
extern Entry *func_0C6AC8(List *list);
extern void func_0C7318(List *list);
extern int func_09BE08(unsigned int id, Rect *out, float value);
extern int func_095D20(Rect *rect);
extern int func_095D50(Rect *rect);
extern int func_095D80(Rect *rect);
extern void func_09CB00(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_09BD58(unsigned int index, int enable);
extern void func_096828(Rect *rect);
extern void func_0967A8(void);
extern void func_09C1A8(int list, unsigned int color, float angle);
extern void func_0BF6D0(void);
extern char *func_10DFE0(int key);
extern void func_10DDB0(char *text, unsigned int length);
extern void func_098148(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0BDBB0(Entry *entry);
extern int func_0BDB70(Entry *entry);
extern int func_0BDB90(Entry *entry);
extern ItemInfo *func_021758(unsigned int item, int level);
extern void func_098BC8(TextBox *box);
extern void func_098C00(TextBox *box);
extern int func_0A9DF8(void);
extern void func_097E90(short x, short y, char *text);
extern void func_096FC0(short x, short y, char *text);
extern void func_0985A0(short x, short y, char *text);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09AC50(int index, Rect *rect, unsigned int color);
extern void func_021168(char *object, char *out, int item, int length);
extern void func_020DA0(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_09CB00(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BE400(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_096370(0xFFFFFFFF);
    entry = func_0C6AC8(&D_0027ADA0);
    func_09BE08(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001B38DC, func_095D50(&line), 1.0f, 1.0f);
    func_09BD58(0x57C, 0);
    func_09BD58(0x57D, 0);
    func_09BD58(0x580, 0);
    func_09BE08(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001B38DC - func_095D80(&line) * 0.5f) + 3;
    if (D_001B27CC != 1.0f)
        func_096828(&clip);
    func_09C1A8(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001B27CC == 1.0f)
        func_0BF6D0();
    func_09BE08(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_09BE08(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_10DFE0(0x20F), 0xFF);
        func_10DDB0(scratch.text, 0x20);
        func_098148(func_095D20(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001B27CC == 1.0f && entry != 0) {
        if (func_0BDBB0(entry)) {
            D_0027AE08.text = func_10DFE0(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_021758(entry->item, -1);

            if (info != 0)
                D_0027AE08.text = func_10DFE0(info->description);
        }
        if (D_001B38E0 != entry) {
            func_098BC8(&D_0027AE08);
            D_001B38E0 = entry;
        }
        func_098C00(&D_0027AE08);
    }
    if (D_001B27CC != 1.0f)
        func_096828(&clip);
    func_09BE08(0x2C6, &line, 0.0f);
    if (func_0A9DF8() == 0x12)
        func_097E90(func_095D20(&line), line.bottom, func_10DFE0(0x28F));
    else
        func_097E90(func_095D20(&line), line.bottom, func_10DFE0(0x1F5));
    func_0C7318(&D_0027ADA0);
    func_09BD58(0x57C, 1);
    func_09BD58(0x57D, 1);
    func_09BD58(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0967A8();
    if (D_001B27CC != 1.0f)
        func_096828(&clip);
    if (D_001B38D8 == 2) {
        char amount[0x100];

        func_099BB0(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_09BE08(0x2B8, &scratch.line, 0.0f);
        func_097E90(func_095D20(&scratch.line), scratch.line.bottom, func_10DFE0(0x234));
        func_09BE08(0x2B7, &scratch.line, 0.0f);
        if (func_0A9DF8() == 0x12)
            func_096370(0xFF00C896);
        sprintf(amount, func_10DFE0(0x236), D_001B27C4);
        func_096FC0(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001B27C8) {
        if (D_001B38D8 == 2) {
            func_09BE08(0x2BA, &line, 0.0f);
            if (func_0A9DF8() == 0x12)
                func_096370(0xFF00C896);
            sprintf(text, D_001CA8A0, func_10DFE0(0x1EE), D_001B27C0 * D_001B27C4);
            func_096FC0(line.left, line.bottom, text);
            affordable = D_001A2F34->money > D_001B27C0 * D_001B27C4;
        } else {
            func_09BE08(0x2BA, &line, 0.0f);
            if (func_0A9DF8() == 0x12)
                func_096370(0xFF00C896);
            sprintf(text, D_001CA8A0, func_10DFE0(0x1EE), D_001B27C0);
            func_096FC0(line.left, line.bottom, text);
            affordable = D_001A2F34->money > D_001B27C0;
        }
    }
    func_09BE08(0x2B6, &line, 0.0f);
    func_09AC50(7, &line, 0xFFFFFFFF);
    func_096370(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_09BE08(0x2BB, &line, 0.0f);
    sprintf(text, D_001CA8A0, func_10DFE0(0x1F4), D_001A2F34->money);
    func_0985A0(line.right, line.bottom, text);
    func_096370(0xFFFFFFFF);
    func_09BE08(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_021758(entry->item, -1);

        if (D_001B27C8) {
            func_096380(0);
            func_09BE08(0x2BD, &scratch.line, 0.0f);
            if (func_0BDBB0(entry)) {
                strncpy(text, func_10DFE0(0x20C), 0xFF);
                func_10DDB0(text, 0x40);
                func_098148(func_095D20(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BDB70(entry)) {
                func_021168(D_001E4410, text, entry->item, 0xFF);
                func_10DDB0(text, 0x40);
                func_098148(func_095D20(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BDB90(entry)) {
                func_020DA0(D_001E4410, text, entry->item, 3, 0xFF);
                func_10DDB0(text, 0x40);
                func_096370(0xFFFFFF89);
                func_096380(0);
                func_098148(func_095D20(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_096370(0xFFFFFFFF);
                func_096380(1);
            } else {
                strncpy(text, func_10DFE0(info->name), 0xFF);
                func_10DDB0(text, 0x40);
                func_098148(func_095D20(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_096380(1);
        }
        if (D_001B27C8 && D_001B27CA) {
            if (D_001B27BC) {
                func_096FC0(line.left, line.bottom, func_10DFE0(0x1CB));
            } else {
                func_096FC0(line.left, line.bottom, func_10DFE0(0x1B8));
                func_096370(0xFF6060D0);
                func_096FC0(line.left + 0x12, line.bottom, func_10DFE0(0x1CC));
                func_096370(0xFFFFFFFF);
            }
        } else {
            func_096FC0(line.left, line.bottom, func_10DFE0(0x1B8));
            func_096370(0xFF6060D0);
            func_096FC0(line.left + 0x12, line.bottom, func_10DFE0(0x1CC));
            func_096370(0xFFFFFFFF);
        }
    }
    func_09BE08(0x2B5, &line, 0.0f);
    func_0985A0(line.right, line.bottom, D_001B38D8 == 2 ? func_10DFE0(0x218) : func_10DFE0(0x1BD));
    func_0967A8();
}
