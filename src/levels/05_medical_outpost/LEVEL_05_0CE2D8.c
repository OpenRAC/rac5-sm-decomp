/* RAC5 role
 * Symbol: func_0CE2D8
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
 * Evidence: func_0D69A0 returns the selected entry of the list, func_023608
 *   the item record with name and description text numbers, D_001E332C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0CF5A8 draws the turning model and func_0A9AC0 the scrolling text
 *   box. D_001F3928 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CE2D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CE2D8 */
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

extern List D_00318860;
extern TextBox D_003188C8;
extern Entry *D_001F3930;
extern Player *D_001E332C;
extern float D_001F281C;
extern float D_001F392C;
extern int D_001F3928;
extern unsigned int D_001F2810;
extern unsigned int D_001F2814;
extern unsigned char D_001F280C;
extern unsigned char D_001F2818;
extern unsigned char D_001F281A;
extern char D_00203360[];
extern char D_00220E40[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A7260(unsigned int color);
extern void func_0A7270(unsigned char value);
extern Entry *func_0D69A0(List *list);
extern void func_0D71F0(List *list);
extern int func_0ACCC8(unsigned int id, Rect *out, float value);
extern int func_0A6C40(Rect *rect);
extern int func_0A6C70(Rect *rect);
extern int func_0A6CA0(Rect *rect);
extern void func_0AD9C0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0ACC18(unsigned int index, int enable);
extern void func_0A76E8(Rect *rect);
extern void func_0A7668(void);
extern void func_0AD068(int list, unsigned int color, float angle);
extern void func_0CF5A8(void);
extern char *func_12DE28(int key);
extern void func_12DBF8(char *text, unsigned int length);
extern void func_0A9008(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0CDA88(Entry *entry);
extern int func_0CDA48(Entry *entry);
extern int func_0CDA68(Entry *entry);
extern ItemInfo *func_023608(unsigned int item, int level);
extern void func_0A9A88(TextBox *box);
extern void func_0A9AC0(TextBox *box);
extern int func_0BA2D8(void);
extern void func_0A8D50(short x, short y, char *text);
extern void func_0A7E80(short x, short y, char *text);
extern void func_0A9460(short x, short y, char *text);
extern void func_0AAA70(short x, short y, short right, short bottom, unsigned int color);
extern void func_0ABB10(int index, Rect *rect, unsigned int color);
extern void func_023168(char *object, char *out, int item, int length);
extern void func_022DA0(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0AD9C0(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0CE2D8(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A7260(0xFFFFFFFF);
    entry = func_0D69A0(&D_00318860);
    func_0ACCC8(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001F392C, func_0A6C70(&line), 1.0f, 1.0f);
    func_0ACC18(0x57C, 0);
    func_0ACC18(0x57D, 0);
    func_0ACC18(0x580, 0);
    func_0ACCC8(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001F392C - func_0A6CA0(&line) * 0.5f) + 3;
    if (D_001F281C != 1.0f)
        func_0A76E8(&clip);
    func_0AD068(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001F281C == 1.0f)
        func_0CF5A8();
    func_0ACCC8(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0ACCC8(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_12DE28(0x20F), 0xFF);
        func_12DBF8(scratch.text, 0x20);
        func_0A9008(func_0A6C40(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001F281C == 1.0f && entry != 0) {
        if (func_0CDA88(entry)) {
            D_003188C8.text = func_12DE28(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_023608(entry->item, -1);

            if (info != 0)
                D_003188C8.text = func_12DE28(info->description);
        }
        if (D_001F3930 != entry) {
            func_0A9A88(&D_003188C8);
            D_001F3930 = entry;
        }
        func_0A9AC0(&D_003188C8);
    }
    if (D_001F281C != 1.0f)
        func_0A76E8(&clip);
    func_0ACCC8(0x2C6, &line, 0.0f);
    if (func_0BA2D8() == 0x12)
        func_0A8D50(func_0A6C40(&line), line.bottom, func_12DE28(0x28F));
    else
        func_0A8D50(func_0A6C40(&line), line.bottom, func_12DE28(0x1F5));
    func_0D71F0(&D_00318860);
    func_0ACC18(0x57C, 1);
    func_0ACC18(0x57D, 1);
    func_0ACC18(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0A7668();
    if (D_001F281C != 1.0f)
        func_0A76E8(&clip);
    if (D_001F3928 == 2) {
        char amount[0x100];

        func_0AAA70(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0ACCC8(0x2B8, &scratch.line, 0.0f);
        func_0A8D50(func_0A6C40(&scratch.line), scratch.line.bottom, func_12DE28(0x234));
        func_0ACCC8(0x2B7, &scratch.line, 0.0f);
        if (func_0BA2D8() == 0x12)
            func_0A7260(0xFF00C896);
        sprintf(amount, func_12DE28(0x236), D_001F2814);
        func_0A7E80(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001F2818) {
        if (D_001F3928 == 2) {
            func_0ACCC8(0x2BA, &line, 0.0f);
            if (func_0BA2D8() == 0x12)
                func_0A7260(0xFF00C896);
            sprintf(text, D_00203360, func_12DE28(0x1EE), D_001F2810 * D_001F2814);
            func_0A7E80(line.left, line.bottom, text);
            affordable = D_001E332C->money > D_001F2810 * D_001F2814;
        } else {
            func_0ACCC8(0x2BA, &line, 0.0f);
            if (func_0BA2D8() == 0x12)
                func_0A7260(0xFF00C896);
            sprintf(text, D_00203360, func_12DE28(0x1EE), D_001F2810);
            func_0A7E80(line.left, line.bottom, text);
            affordable = D_001E332C->money > D_001F2810;
        }
    }
    func_0ACCC8(0x2B6, &line, 0.0f);
    func_0ABB10(7, &line, 0xFFFFFFFF);
    func_0A7260(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0ACCC8(0x2BB, &line, 0.0f);
    sprintf(text, D_00203360, func_12DE28(0x1F4), D_001E332C->money);
    func_0A9460(line.right, line.bottom, text);
    func_0A7260(0xFFFFFFFF);
    func_0ACCC8(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_023608(entry->item, -1);

        if (D_001F2818) {
            func_0A7270(0);
            func_0ACCC8(0x2BD, &scratch.line, 0.0f);
            if (func_0CDA88(entry)) {
                strncpy(text, func_12DE28(0x20C), 0xFF);
                func_12DBF8(text, 0x40);
                func_0A9008(func_0A6C40(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CDA48(entry)) {
                func_023168(D_00220E40, text, entry->item, 0xFF);
                func_12DBF8(text, 0x40);
                func_0A9008(func_0A6C40(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0CDA68(entry)) {
                func_022DA0(D_00220E40, text, entry->item, 4, 0xFF);
                func_12DBF8(text, 0x40);
                func_0A7260(0xFFFFFF89);
                func_0A7270(0);
                func_0A9008(func_0A6C40(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A7260(0xFFFFFFFF);
                func_0A7270(1);
            } else {
                strncpy(text, func_12DE28(info->name), 0xFF);
                func_12DBF8(text, 0x40);
                func_0A9008(func_0A6C40(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A7270(1);
        }
        if (D_001F2818 && D_001F281A) {
            if (D_001F280C) {
                func_0A7E80(line.left, line.bottom, func_12DE28(0x1CB));
            } else {
                func_0A7E80(line.left, line.bottom, func_12DE28(0x1B8));
                func_0A7260(0xFF6060D0);
                func_0A7E80(line.left + 0x12, line.bottom, func_12DE28(0x1CC));
                func_0A7260(0xFFFFFFFF);
            }
        } else {
            func_0A7E80(line.left, line.bottom, func_12DE28(0x1B8));
            func_0A7260(0xFF6060D0);
            func_0A7E80(line.left + 0x12, line.bottom, func_12DE28(0x1CC));
            func_0A7260(0xFFFFFFFF);
        }
    }
    func_0ACCC8(0x2B5, &line, 0.0f);
    func_0A9460(line.right, line.bottom, D_001F3928 == 2 ? func_12DE28(0x218) : func_12DE28(0x1BD));
    func_0A7668();
}
