/* RAC5 role
 * Symbol: func_0D55C8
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
 * Evidence: func_0DDCB8 returns the selected entry of the list, func_0242F0
 *   the item record with name and description text numbers, D_0020D12C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0D6898 draws the turning model and func_0B0750 the scrolling text
 *   box. D_0021DA68 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D55C8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D55C8 */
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

extern List D_003471A0;
extern TextBox D_00347208;
extern Entry *D_0021DA70;
extern Player *D_0020D12C;
extern float D_0021C95C;
extern float D_0021DA6C;
extern int D_0021DA68;
extern unsigned int D_0021C950;
extern unsigned int D_0021C954;
extern unsigned char D_0021C94C;
extern unsigned char D_0021C958;
extern unsigned char D_0021C95A;
extern char D_0022DDE0[];
extern char D_0024F950[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0ADEF0(unsigned int color);
extern void func_0ADF00(unsigned char value);
extern Entry *func_0DDCB8(List *list);
extern void func_0DE508(List *list);
extern int func_0B3958(unsigned int id, Rect *out, float value);
extern int func_0AD890(Rect *rect);
extern int func_0AD8C0(Rect *rect);
extern int func_0AD8F0(Rect *rect);
extern void func_0B4650(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0B38A8(unsigned int index, int enable);
extern void func_0AE378(Rect *rect);
extern void func_0AE2F8(void);
extern void func_0B3CF8(int list, unsigned int color, float angle);
extern void func_0D6898(void);
extern char *func_13E930(int key);
extern void func_13E700(char *text, unsigned int length);
extern void func_0AFC98(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0D4D78(Entry *entry);
extern int func_0D4D38(Entry *entry);
extern int func_0D4D58(Entry *entry);
extern ItemInfo *func_0242F0(unsigned int item, int level);
extern void func_0B0718(TextBox *box);
extern void func_0B0750(TextBox *box);
extern int func_0C1540(void);
extern void func_0AF9E0(short x, short y, char *text);
extern void func_0AEB10(short x, short y, char *text);
extern void func_0B00F0(short x, short y, char *text);
extern void func_0B1700(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B27A0(int index, Rect *rect, unsigned int color);
extern void func_023E50(char *object, char *out, int item, int length);
extern void func_023A88(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0B4650(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0D55C8(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0ADEF0(0xFFFFFFFF);
    entry = func_0DDCB8(&D_003471A0);
    func_0B3958(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0021DA6C, func_0AD8C0(&line), 1.0f, 1.0f);
    func_0B38A8(0x57C, 0);
    func_0B38A8(0x57D, 0);
    func_0B38A8(0x580, 0);
    func_0B3958(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0021DA6C - func_0AD8F0(&line) * 0.5f) + 3;
    if (D_0021C95C != 1.0f)
        func_0AE378(&clip);
    func_0B3CF8(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0021C95C == 1.0f)
        func_0D6898();
    func_0B3958(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0B3958(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_13E930(0x20F), 0xFF);
        func_13E700(scratch.text, 0x20);
        func_0AFC98(func_0AD890(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0021C95C == 1.0f && entry != 0) {
        if (func_0D4D78(entry)) {
            D_00347208.text = func_13E930(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_0242F0(entry->item, -1);

            if (info != 0)
                D_00347208.text = func_13E930(info->description);
        }
        if (D_0021DA70 != entry) {
            func_0B0718(&D_00347208);
            D_0021DA70 = entry;
        }
        func_0B0750(&D_00347208);
    }
    if (D_0021C95C != 1.0f)
        func_0AE378(&clip);
    func_0B3958(0x2C6, &line, 0.0f);
    if (func_0C1540() == 0x12)
        func_0AF9E0(func_0AD890(&line), line.bottom, func_13E930(0x28F));
    else
        func_0AF9E0(func_0AD890(&line), line.bottom, func_13E930(0x1F5));
    func_0DE508(&D_003471A0);
    func_0B38A8(0x57C, 1);
    func_0B38A8(0x57D, 1);
    func_0B38A8(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0AE2F8();
    if (D_0021C95C != 1.0f)
        func_0AE378(&clip);
    if (D_0021DA68 == 2) {
        char amount[0x100];

        func_0B1700(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0B3958(0x2B8, &scratch.line, 0.0f);
        func_0AF9E0(func_0AD890(&scratch.line), scratch.line.bottom, func_13E930(0x234));
        func_0B3958(0x2B7, &scratch.line, 0.0f);
        if (func_0C1540() == 0x12)
            func_0ADEF0(0xFF00C896);
        sprintf(amount, func_13E930(0x236), D_0021C954);
        func_0AEB10(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_0021C958) {
        if (D_0021DA68 == 2) {
            func_0B3958(0x2BA, &line, 0.0f);
            if (func_0C1540() == 0x12)
                func_0ADEF0(0xFF00C896);
            sprintf(text, D_0022DDE0, func_13E930(0x1EE), D_0021C950 * D_0021C954);
            func_0AEB10(line.left, line.bottom, text);
            affordable = D_0020D12C->money > D_0021C950 * D_0021C954;
        } else {
            func_0B3958(0x2BA, &line, 0.0f);
            if (func_0C1540() == 0x12)
                func_0ADEF0(0xFF00C896);
            sprintf(text, D_0022DDE0, func_13E930(0x1EE), D_0021C950);
            func_0AEB10(line.left, line.bottom, text);
            affordable = D_0020D12C->money > D_0021C950;
        }
    }
    func_0B3958(0x2B6, &line, 0.0f);
    func_0B27A0(7, &line, 0xFFFFFFFF);
    func_0ADEF0(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0B3958(0x2BB, &line, 0.0f);
    sprintf(text, D_0022DDE0, func_13E930(0x1F4), D_0020D12C->money);
    func_0B00F0(line.right, line.bottom, text);
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_0242F0(entry->item, -1);

        if (D_0021C958) {
            func_0ADF00(0);
            func_0B3958(0x2BD, &scratch.line, 0.0f);
            if (func_0D4D78(entry)) {
                strncpy(text, func_13E930(0x20C), 0xFF);
                func_13E700(text, 0x40);
                func_0AFC98(func_0AD890(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D4D38(entry)) {
                func_023E50(D_0024F950, text, entry->item, 0xFF);
                func_13E700(text, 0x40);
                func_0AFC98(func_0AD890(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D4D58(entry)) {
                func_023A88(D_0024F950, text, entry->item, 4, 0xFF);
                func_13E700(text, 0x40);
                func_0ADEF0(0xFFFFFF89);
                func_0ADF00(0);
                func_0AFC98(func_0AD890(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0ADEF0(0xFFFFFFFF);
                func_0ADF00(1);
            } else {
                strncpy(text, func_13E930(info->name), 0xFF);
                func_13E700(text, 0x40);
                func_0AFC98(func_0AD890(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0ADF00(1);
        }
        if (D_0021C958 && D_0021C95A) {
            if (D_0021C94C) {
                func_0AEB10(line.left, line.bottom, func_13E930(0x1CB));
            } else {
                func_0AEB10(line.left, line.bottom, func_13E930(0x1B8));
                func_0ADEF0(0xFF6060D0);
                func_0AEB10(line.left + 0x12, line.bottom, func_13E930(0x1CC));
                func_0ADEF0(0xFFFFFFFF);
            }
        } else {
            func_0AEB10(line.left, line.bottom, func_13E930(0x1B8));
            func_0ADEF0(0xFF6060D0);
            func_0AEB10(line.left + 0x12, line.bottom, func_13E930(0x1CC));
            func_0ADEF0(0xFFFFFFFF);
        }
    }
    func_0B3958(0x2B5, &line, 0.0f);
    func_0B00F0(line.right, line.bottom, D_0021DA68 == 2 ? func_13E930(0x218) : func_13E930(0x1BD));
    func_0AE2F8();
}
