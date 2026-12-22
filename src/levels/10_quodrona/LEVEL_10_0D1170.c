/* RAC5 role
 * Symbol: func_0D1170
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
 * Evidence: func_0D9838 returns the selected entry of the list, func_023FD8
 *   the item record with name and description text numbers, D_001FCFAC with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0D2440 draws the turning model and func_0AC618 the scrolling text
 *   box. D_0020D5A8 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D1170; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D1170 */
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

extern List D_00335DA0;
extern TextBox D_00335E08;
extern Entry *D_0020D5B0;
extern Player *D_001FCFAC;
extern float D_0020C49C;
extern float D_0020D5AC;
extern int D_0020D5A8;
extern unsigned int D_0020C490;
extern unsigned int D_0020C494;
extern unsigned char D_0020C48C;
extern unsigned char D_0020C498;
extern unsigned char D_0020C49A;
extern char D_0021D3E0[];
extern char D_0023E540[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A9DB8(unsigned int color);
extern void func_0A9DC8(unsigned char value);
extern Entry *func_0D9838(List *list);
extern void func_0DA088(List *list);
extern int func_0AF820(unsigned int id, Rect *out, float value);
extern int func_0A9798(Rect *rect);
extern int func_0A97C8(Rect *rect);
extern int func_0A97F8(Rect *rect);
extern void func_0B0518(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0AF770(unsigned int index, int enable);
extern void func_0AA240(Rect *rect);
extern void func_0AA1C0(void);
extern void func_0AFBC0(int list, unsigned int color, float angle);
extern void func_0D2440(void);
extern char *func_130310(int key);
extern void func_1300E0(char *text, unsigned int length);
extern void func_0ABB60(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0D0920(Entry *entry);
extern int func_0D08E0(Entry *entry);
extern int func_0D0900(Entry *entry);
extern ItemInfo *func_023FD8(unsigned int item, int level);
extern void func_0AC5E0(TextBox *box);
extern void func_0AC618(TextBox *box);
extern int func_0BD078(void);
extern void func_0AB8A8(short x, short y, char *text);
extern void func_0AA9D8(short x, short y, char *text);
extern void func_0ABFB8(short x, short y, char *text);
extern void func_0AD5C8(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AE668(int index, Rect *rect, unsigned int color);
extern void func_0239D0(char *object, char *out, int item, int length);
extern void func_023608(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0B0518(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0D1170(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A9DB8(0xFFFFFFFF);
    entry = func_0D9838(&D_00335DA0);
    func_0AF820(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0020D5AC, func_0A97C8(&line), 1.0f, 1.0f);
    func_0AF770(0x57C, 0);
    func_0AF770(0x57D, 0);
    func_0AF770(0x580, 0);
    func_0AF820(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0020D5AC - func_0A97F8(&line) * 0.5f) + 3;
    if (D_0020C49C != 1.0f)
        func_0AA240(&clip);
    func_0AFBC0(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0020C49C == 1.0f)
        func_0D2440();
    func_0AF820(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0AF820(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_130310(0x20F), 0xFF);
        func_1300E0(scratch.text, 0x20);
        func_0ABB60(func_0A9798(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0020C49C == 1.0f && entry != 0) {
        if (func_0D0920(entry)) {
            D_00335E08.text = func_130310(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_023FD8(entry->item, -1);

            if (info != 0)
                D_00335E08.text = func_130310(info->description);
        }
        if (D_0020D5B0 != entry) {
            func_0AC5E0(&D_00335E08);
            D_0020D5B0 = entry;
        }
        func_0AC618(&D_00335E08);
    }
    if (D_0020C49C != 1.0f)
        func_0AA240(&clip);
    func_0AF820(0x2C6, &line, 0.0f);
    if (func_0BD078() == 0x12)
        func_0AB8A8(func_0A9798(&line), line.bottom, func_130310(0x28F));
    else
        func_0AB8A8(func_0A9798(&line), line.bottom, func_130310(0x1F5));
    func_0DA088(&D_00335DA0);
    func_0AF770(0x57C, 1);
    func_0AF770(0x57D, 1);
    func_0AF770(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0AA1C0();
    if (D_0020C49C != 1.0f)
        func_0AA240(&clip);
    if (D_0020D5A8 == 2) {
        char amount[0x100];

        func_0AD5C8(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0AF820(0x2B8, &scratch.line, 0.0f);
        func_0AB8A8(func_0A9798(&scratch.line), scratch.line.bottom, func_130310(0x234));
        func_0AF820(0x2B7, &scratch.line, 0.0f);
        if (func_0BD078() == 0x12)
            func_0A9DB8(0xFF00C896);
        sprintf(amount, func_130310(0x236), D_0020C494);
        func_0AA9D8(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_0020C498) {
        if (D_0020D5A8 == 2) {
            func_0AF820(0x2BA, &line, 0.0f);
            if (func_0BD078() == 0x12)
                func_0A9DB8(0xFF00C896);
            sprintf(text, D_0021D3E0, func_130310(0x1EE), D_0020C490 * D_0020C494);
            func_0AA9D8(line.left, line.bottom, text);
            affordable = D_001FCFAC->money > D_0020C490 * D_0020C494;
        } else {
            func_0AF820(0x2BA, &line, 0.0f);
            if (func_0BD078() == 0x12)
                func_0A9DB8(0xFF00C896);
            sprintf(text, D_0021D3E0, func_130310(0x1EE), D_0020C490);
            func_0AA9D8(line.left, line.bottom, text);
            affordable = D_001FCFAC->money > D_0020C490;
        }
    }
    func_0AF820(0x2B6, &line, 0.0f);
    func_0AE668(7, &line, 0xFFFFFFFF);
    func_0A9DB8(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0AF820(0x2BB, &line, 0.0f);
    sprintf(text, D_0021D3E0, func_130310(0x1F4), D_001FCFAC->money);
    func_0ABFB8(line.right, line.bottom, text);
    func_0A9DB8(0xFFFFFFFF);
    func_0AF820(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_023FD8(entry->item, -1);

        if (D_0020C498) {
            func_0A9DC8(0);
            func_0AF820(0x2BD, &scratch.line, 0.0f);
            if (func_0D0920(entry)) {
                strncpy(text, func_130310(0x20C), 0xFF);
                func_1300E0(text, 0x40);
                func_0ABB60(func_0A9798(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D08E0(entry)) {
                func_0239D0(D_0023E540, text, entry->item, 0xFF);
                func_1300E0(text, 0x40);
                func_0ABB60(func_0A9798(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D0900(entry)) {
                func_023608(D_0023E540, text, entry->item, 4, 0xFF);
                func_1300E0(text, 0x40);
                func_0A9DB8(0xFFFFFF89);
                func_0A9DC8(0);
                func_0ABB60(func_0A9798(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A9DB8(0xFFFFFFFF);
                func_0A9DC8(1);
            } else {
                strncpy(text, func_130310(info->name), 0xFF);
                func_1300E0(text, 0x40);
                func_0ABB60(func_0A9798(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A9DC8(1);
        }
        if (D_0020C498 && D_0020C49A) {
            if (D_0020C48C) {
                func_0AA9D8(line.left, line.bottom, func_130310(0x1CB));
            } else {
                func_0AA9D8(line.left, line.bottom, func_130310(0x1B8));
                func_0A9DB8(0xFF6060D0);
                func_0AA9D8(line.left + 0x12, line.bottom, func_130310(0x1CC));
                func_0A9DB8(0xFFFFFFFF);
            }
        } else {
            func_0AA9D8(line.left, line.bottom, func_130310(0x1B8));
            func_0A9DB8(0xFF6060D0);
            func_0AA9D8(line.left + 0x12, line.bottom, func_130310(0x1CC));
            func_0A9DB8(0xFFFFFFFF);
        }
    }
    func_0AF820(0x2B5, &line, 0.0f);
    func_0ABFB8(line.right, line.bottom, D_0020D5A8 == 2 ? func_130310(0x218) : func_130310(0x1BD));
    func_0AA1C0();
}
