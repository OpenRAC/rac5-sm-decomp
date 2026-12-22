/* RAC5 role
 * Symbol: func_0CFB18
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
 * Evidence: func_0D81E0 returns the selected entry of the list, func_024540
 *   the item record with name and description text numbers, D_0020C62C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0D0DE8 draws the turning model and func_0AB280 the scrolling text
 *   box. D_0021CC28 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CFB18; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CFB18 */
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

extern List D_00347820;
extern TextBox D_00347888;
extern Entry *D_0021CC30;
extern Player *D_0020C62C;
extern float D_0021BB1C;
extern float D_0021CC2C;
extern int D_0021CC28;
extern unsigned int D_0021BB10;
extern unsigned int D_0021BB14;
extern unsigned char D_0021BB0C;
extern unsigned char D_0021BB18;
extern unsigned char D_0021BB1A;
extern char D_0022D360[];
extern char D_0024FFC0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A8A20(unsigned int color);
extern void func_0A8A30(unsigned char value);
extern Entry *func_0D81E0(List *list);
extern void func_0D8A30(List *list);
extern int func_0AE488(unsigned int id, Rect *out, float value);
extern int func_0A8400(Rect *rect);
extern int func_0A8430(Rect *rect);
extern int func_0A8460(Rect *rect);
extern void func_0AF180(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0AE3D8(unsigned int index, int enable);
extern void func_0A8EA8(Rect *rect);
extern void func_0A8E28(void);
extern void func_0AE828(int list, unsigned int color, float angle);
extern void func_0D0DE8(void);
extern char *func_130878(int key);
extern void func_130648(char *text, unsigned int length);
extern void func_0AA7C8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0CF2C8(Entry *entry);
extern int func_0CF288(Entry *entry);
extern int func_0CF2A8(Entry *entry);
extern ItemInfo *func_024540(unsigned int item, int level);
extern void func_0AB248(TextBox *box);
extern void func_0AB280(TextBox *box);
extern int func_0BBB18(void);
extern void func_0AA510(short x, short y, char *text);
extern void func_0A9640(short x, short y, char *text);
extern void func_0AAC20(short x, short y, char *text);
extern void func_0AC230(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AD2D0(int index, Rect *rect, unsigned int color);
extern void func_023F38(char *object, char *out, int item, int length);
extern void func_023B70(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0AF180(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0CFB18(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A8A20(0xFFFFFFFF);
    entry = func_0D81E0(&D_00347820);
    func_0AE488(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0021CC2C, func_0A8430(&line), 1.0f, 1.0f);
    func_0AE3D8(0x57C, 0);
    func_0AE3D8(0x57D, 0);
    func_0AE3D8(0x580, 0);
    func_0AE488(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0021CC2C - func_0A8460(&line) * 0.5f) + 3;
    if (D_0021BB1C != 1.0f)
        func_0A8EA8(&clip);
    func_0AE828(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0021BB1C == 1.0f)
        func_0D0DE8();
    func_0AE488(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0AE488(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_130878(0x20F), 0xFF);
        func_130648(scratch.text, 0x20);
        func_0AA7C8(func_0A8400(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0021BB1C == 1.0f && entry != 0) {
        if (func_0CF2C8(entry)) {
            D_00347888.text = func_130878(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_024540(entry->item, -1);

            if (info != 0)
                D_00347888.text = func_130878(info->description);
        }
        if (D_0021CC30 != entry) {
            func_0AB248(&D_00347888);
            D_0021CC30 = entry;
        }
        func_0AB280(&D_00347888);
    }
    if (D_0021BB1C != 1.0f)
        func_0A8EA8(&clip);
    func_0AE488(0x2C6, &line, 0.0f);
    if (func_0BBB18() == 0x12)
        func_0AA510(func_0A8400(&line), line.bottom, func_130878(0x28F));
    else
        func_0AA510(func_0A8400(&line), line.bottom, func_130878(0x1F5));
    func_0D8A30(&D_00347820);
    func_0AE3D8(0x57C, 1);
    func_0AE3D8(0x57D, 1);
    func_0AE3D8(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0A8E28();
    if (D_0021BB1C != 1.0f)
        func_0A8EA8(&clip);
    if (D_0021CC28 == 2) {
        char amount[0x100];

        func_0AC230(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0AE488(0x2B8, &scratch.line, 0.0f);
        func_0AA510(func_0A8400(&scratch.line), scratch.line.bottom, func_130878(0x234));
        func_0AE488(0x2B7, &scratch.line, 0.0f);
        if (func_0BBB18() == 0x12)
            func_0A8A20(0xFF00C896);
        sprintf(amount, func_130878(0x236), D_0021BB14);
        func_0A9640(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_0021BB18) {
        if (D_0021CC28 == 2) {
            func_0AE488(0x2BA, &line, 0.0f);
            if (func_0BBB18() == 0x12)
                func_0A8A20(0xFF00C896);
            sprintf(text, D_0022D360, func_130878(0x1EE), D_0021BB10 * D_0021BB14);
            func_0A9640(line.left, line.bottom, text);
            affordable = D_0020C62C->money > D_0021BB10 * D_0021BB14;
        } else {
            func_0AE488(0x2BA, &line, 0.0f);
            if (func_0BBB18() == 0x12)
                func_0A8A20(0xFF00C896);
            sprintf(text, D_0022D360, func_130878(0x1EE), D_0021BB10);
            func_0A9640(line.left, line.bottom, text);
            affordable = D_0020C62C->money > D_0021BB10;
        }
    }
    func_0AE488(0x2B6, &line, 0.0f);
    func_0AD2D0(7, &line, 0xFFFFFFFF);
    func_0A8A20(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0AE488(0x2BB, &line, 0.0f);
    sprintf(text, D_0022D360, func_130878(0x1F4), D_0020C62C->money);
    func_0AAC20(line.right, line.bottom, text);
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_024540(entry->item, -1);

        if (D_0021BB18) {
            func_0A8A30(0);
            func_0AE488(0x2BD, &scratch.line, 0.0f);
            if (func_0CF2C8(entry)) {
                strncpy(text, func_130878(0x20C), 0xFF);
                func_130648(text, 0x40);
                func_0AA7C8(func_0A8400(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CF288(entry)) {
                func_023F38(D_0024FFC0, text, entry->item, 0xFF);
                func_130648(text, 0x40);
                func_0AA7C8(func_0A8400(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CF2A8(entry)) {
                func_023B70(D_0024FFC0, text, entry->item, 4, 0xFF);
                func_130648(text, 0x40);
                func_0A8A20(0xFFFFFF89);
                func_0A8A30(0);
                func_0AA7C8(func_0A8400(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A8A20(0xFFFFFFFF);
                func_0A8A30(1);
            } else {
                strncpy(text, func_130878(info->name), 0xFF);
                func_130648(text, 0x40);
                func_0AA7C8(func_0A8400(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A8A30(1);
        }
        if (D_0021BB18 && D_0021BB1A) {
            if (D_0021BB0C) {
                func_0A9640(line.left, line.bottom, func_130878(0x1CB));
            } else {
                func_0A9640(line.left, line.bottom, func_130878(0x1B8));
                func_0A8A20(0xFF6060D0);
                func_0A9640(line.left + 0x12, line.bottom, func_130878(0x1CC));
                func_0A8A20(0xFFFFFFFF);
            }
        } else {
            func_0A9640(line.left, line.bottom, func_130878(0x1B8));
            func_0A8A20(0xFF6060D0);
            func_0A9640(line.left + 0x12, line.bottom, func_130878(0x1CC));
            func_0A8A20(0xFFFFFFFF);
        }
    }
    func_0AE488(0x2B5, &line, 0.0f);
    func_0AAC20(line.right, line.bottom, D_0021CC28 == 2 ? func_130878(0x218) : func_130878(0x1BD));
    func_0A8E28();
}
