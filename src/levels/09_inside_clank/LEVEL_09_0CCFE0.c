/* RAC5 role
 * Symbol: func_0CCFE0
 * Name: DrawVendorMenu
 * Kind: descriptive
 * Subsystem: Vendor / Menu
 * Confidence: high
 * Behavior: Draws the vendor menu page. It draws the item list, clipped
 *   while the page still slides in, the turning model and the description box
 *   of the chosen entry once the page is in place, and restarts the scrolling
 *   of the description when the choice changes. It then draws the buy amount
 *   window over a darkened screen in the amount state, the price for one or
 *   several units, the money of the player in white or red depending on
 *   whether it is enough, the name of the item, weapon upgrade or armour, and
 *   the button captions for buying and leaving.
 * Evidence: func_0D56A8 returns the selected entry of the list, func_023968
 *   the item record with name and description text numbers, D_001DDDAC with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0CE2B0 draws the turning model and func_0A87B0 the scrolling text
 *   box. D_001EE3A8 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CCFE0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CCFE0 */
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

extern List D_00314120;
extern TextBox D_00314188;
extern Entry *D_001EE3B0;
extern Player *D_001DDDAC;
extern float D_001ED29C;
extern float D_001EE3AC;
extern int D_001EE3A8;
extern unsigned int D_001ED290;
extern unsigned int D_001ED294;
extern unsigned char D_001ED28C;
extern unsigned char D_001ED298;
extern unsigned char D_001ED29A;
extern char D_001FE060[];
extern char D_0021C8C0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A5F50(unsigned int color);
extern void func_0A5F60(unsigned char value);
extern Entry *func_0D56A8(List *list);
extern void func_0D5EF8(List *list);
extern int func_0AB9B8(unsigned int id, Rect *out, float value);
extern int func_0A5930(Rect *rect);
extern int func_0A5960(Rect *rect);
extern int func_0A5990(Rect *rect);
extern void func_0AC6B0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0AB908(unsigned int index, int enable);
extern void func_0A63D8(Rect *rect);
extern void func_0A6358(void);
extern void func_0ABD58(int list, unsigned int color, float angle);
extern void func_0CE2B0(void);
extern char *func_12B448(int key);
extern void func_12B218(char *text, unsigned int length);
extern void func_0A7CF8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0CC790(Entry *entry);
extern int func_0CC750(Entry *entry);
extern int func_0CC770(Entry *entry);
extern ItemInfo *func_023968(unsigned int item, int level);
extern void func_0A8778(TextBox *box);
extern void func_0A87B0(TextBox *box);
extern int func_0B8FE0(void);
extern void func_0A7A40(short x, short y, char *text);
extern void func_0A6B70(short x, short y, char *text);
extern void func_0A8150(short x, short y, char *text);
extern void func_0A9760(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AA800(int index, Rect *rect, unsigned int color);
extern void func_023360(char *object, char *out, int item, int length);
extern void func_022F98(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0AC6B0(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0CCFE0(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A5F50(0xFFFFFFFF);
    entry = func_0D56A8(&D_00314120);
    func_0AB9B8(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001EE3AC, func_0A5960(&line), 1.0f, 1.0f);
    func_0AB908(0x57C, 0);
    func_0AB908(0x57D, 0);
    func_0AB908(0x580, 0);
    func_0AB9B8(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001EE3AC - func_0A5990(&line) * 0.5f) + 3;
    if (D_001ED29C != 1.0f)
        func_0A63D8(&clip);
    func_0ABD58(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001ED29C == 1.0f)
        func_0CE2B0();
    func_0AB9B8(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0AB9B8(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_12B448(0x20F), 0xFF);
        func_12B218(scratch.text, 0x20);
        func_0A7CF8(func_0A5930(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001ED29C == 1.0f && entry != 0) {
        if (func_0CC790(entry)) {
            D_00314188.text = func_12B448(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_023968(entry->item, -1);

            if (info != 0)
                D_00314188.text = func_12B448(info->description);
        }
        if (D_001EE3B0 != entry) {
            func_0A8778(&D_00314188);
            D_001EE3B0 = entry;
        }
        func_0A87B0(&D_00314188);
    }
    if (D_001ED29C != 1.0f)
        func_0A63D8(&clip);
    func_0AB9B8(0x2C6, &line, 0.0f);
    if (func_0B8FE0() == 0x12)
        func_0A7A40(func_0A5930(&line), line.bottom, func_12B448(0x28F));
    else
        func_0A7A40(func_0A5930(&line), line.bottom, func_12B448(0x1F5));
    func_0D5EF8(&D_00314120);
    func_0AB908(0x57C, 1);
    func_0AB908(0x57D, 1);
    func_0AB908(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0A6358();
    if (D_001ED29C != 1.0f)
        func_0A63D8(&clip);
    if (D_001EE3A8 == 2) {
        char amount[0x100];

        func_0A9760(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0AB9B8(0x2B8, &scratch.line, 0.0f);
        func_0A7A40(func_0A5930(&scratch.line), scratch.line.bottom, func_12B448(0x234));
        func_0AB9B8(0x2B7, &scratch.line, 0.0f);
        if (func_0B8FE0() == 0x12)
            func_0A5F50(0xFF00C896);
        sprintf(amount, func_12B448(0x236), D_001ED294);
        func_0A6B70(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001ED298) {
        if (D_001EE3A8 == 2) {
            func_0AB9B8(0x2BA, &line, 0.0f);
            if (func_0B8FE0() == 0x12)
                func_0A5F50(0xFF00C896);
            sprintf(text, D_001FE060, func_12B448(0x1EE), D_001ED290 * D_001ED294);
            func_0A6B70(line.left, line.bottom, text);
            affordable = D_001DDDAC->money > D_001ED290 * D_001ED294;
        } else {
            func_0AB9B8(0x2BA, &line, 0.0f);
            if (func_0B8FE0() == 0x12)
                func_0A5F50(0xFF00C896);
            sprintf(text, D_001FE060, func_12B448(0x1EE), D_001ED290);
            func_0A6B70(line.left, line.bottom, text);
            affordable = D_001DDDAC->money > D_001ED290;
        }
    }
    func_0AB9B8(0x2B6, &line, 0.0f);
    func_0AA800(7, &line, 0xFFFFFFFF);
    func_0A5F50(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0AB9B8(0x2BB, &line, 0.0f);
    sprintf(text, D_001FE060, func_12B448(0x1F4), D_001DDDAC->money);
    func_0A8150(line.right, line.bottom, text);
    func_0A5F50(0xFFFFFFFF);
    func_0AB9B8(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_023968(entry->item, -1);

        if (D_001ED298) {
            func_0A5F60(0);
            func_0AB9B8(0x2BD, &scratch.line, 0.0f);
            if (func_0CC790(entry)) {
                strncpy(text, func_12B448(0x20C), 0xFF);
                func_12B218(text, 0x40);
                func_0A7CF8(func_0A5930(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CC750(entry)) {
                func_023360(D_0021C8C0, text, entry->item, 0xFF);
                func_12B218(text, 0x40);
                func_0A7CF8(func_0A5930(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CC770(entry)) {
                func_022F98(D_0021C8C0, text, entry->item, 4, 0xFF);
                func_12B218(text, 0x40);
                func_0A5F50(0xFFFFFF89);
                func_0A5F60(0);
                func_0A7CF8(func_0A5930(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A5F50(0xFFFFFFFF);
                func_0A5F60(1);
            } else {
                strncpy(text, func_12B448(info->name), 0xFF);
                func_12B218(text, 0x40);
                func_0A7CF8(func_0A5930(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A5F60(1);
        }
        if (D_001ED298 && D_001ED29A) {
            if (D_001ED28C) {
                func_0A6B70(line.left, line.bottom, func_12B448(0x1CB));
            } else {
                func_0A6B70(line.left, line.bottom, func_12B448(0x1B8));
                func_0A5F50(0xFF6060D0);
                func_0A6B70(line.left + 0x12, line.bottom, func_12B448(0x1CC));
                func_0A5F50(0xFFFFFFFF);
            }
        } else {
            func_0A6B70(line.left, line.bottom, func_12B448(0x1B8));
            func_0A5F50(0xFF6060D0);
            func_0A6B70(line.left + 0x12, line.bottom, func_12B448(0x1CC));
            func_0A5F50(0xFFFFFFFF);
        }
    }
    func_0AB9B8(0x2B5, &line, 0.0f);
    func_0A8150(line.right, line.bottom, D_001EE3A8 == 2 ? func_12B448(0x218) : func_12B448(0x1BD));
    func_0A6358();
}
