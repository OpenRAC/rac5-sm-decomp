/* RAC5 role
 * Symbol: func_0C9670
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
 * Evidence: func_0D1D60 returns the selected entry of the list, func_022448
 *   the item record with name and description text numbers, D_001C4C2C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0CA940 draws the turning model and func_0A4D78 the scrolling text
 *   box. D_001D5228 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C9670; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C9670 */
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

extern List D_002F8860;
extern TextBox D_002F88C8;
extern Entry *D_001D5230;
extern Player *D_001C4C2C;
extern float D_001D411C;
extern float D_001D522C;
extern int D_001D5228;
extern unsigned int D_001D4110;
extern unsigned int D_001D4114;
extern unsigned char D_001D410C;
extern unsigned char D_001D4118;
extern unsigned char D_001D411A;
extern char D_001E51E0[];
extern char D_00201040[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A2518(unsigned int color);
extern void func_0A2528(unsigned char value);
extern Entry *func_0D1D60(List *list);
extern void func_0D25B0(List *list);
extern int func_0A7F80(unsigned int id, Rect *out, float value);
extern int func_0A1EF8(Rect *rect);
extern int func_0A1F28(Rect *rect);
extern int func_0A1F58(Rect *rect);
extern void func_0A8C78(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0A7ED0(unsigned int index, int enable);
extern void func_0A29A0(Rect *rect);
extern void func_0A2920(void);
extern void func_0A8320(int list, unsigned int color, float angle);
extern void func_0CA940(void);
extern char *func_127FB0(int key);
extern void func_127D80(char *text, unsigned int length);
extern void func_0A42C0(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0C8E20(Entry *entry);
extern int func_0C8DE0(Entry *entry);
extern int func_0C8E00(Entry *entry);
extern ItemInfo *func_022448(unsigned int item, int level);
extern void func_0A4D40(TextBox *box);
extern void func_0A4D78(TextBox *box);
extern int func_0B55F0(void);
extern void func_0A4008(short x, short y, char *text);
extern void func_0A3138(short x, short y, char *text);
extern void func_0A4718(short x, short y, char *text);
extern void func_0A5D28(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A6DC8(int index, Rect *rect, unsigned int color);
extern void func_021E40(char *object, char *out, int item, int length);
extern void func_021B80(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0A8C78(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0C9670(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A2518(0xFFFFFFFF);
    entry = func_0D1D60(&D_002F8860);
    func_0A7F80(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001D522C, func_0A1F28(&line), 1.0f, 1.0f);
    func_0A7ED0(0x57C, 0);
    func_0A7ED0(0x57D, 0);
    func_0A7ED0(0x580, 0);
    func_0A7F80(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001D522C - func_0A1F58(&line) * 0.5f) + 3;
    if (D_001D411C != 1.0f)
        func_0A29A0(&clip);
    func_0A8320(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001D411C == 1.0f)
        func_0CA940();
    func_0A7F80(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0A7F80(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_127FB0(0x20F), 0xFF);
        func_127D80(scratch.text, 0x20);
        func_0A42C0(func_0A1EF8(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001D411C == 1.0f && entry != 0) {
        if (func_0C8E20(entry)) {
            D_002F88C8.text = func_127FB0(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_022448(entry->item, -1);

            if (info != 0)
                D_002F88C8.text = func_127FB0(info->description);
        }
        if (D_001D5230 != entry) {
            func_0A4D40(&D_002F88C8);
            D_001D5230 = entry;
        }
        func_0A4D78(&D_002F88C8);
    }
    if (D_001D411C != 1.0f)
        func_0A29A0(&clip);
    func_0A7F80(0x2C6, &line, 0.0f);
    if (func_0B55F0() == 0x12)
        func_0A4008(func_0A1EF8(&line), line.bottom, func_127FB0(0x28F));
    else
        func_0A4008(func_0A1EF8(&line), line.bottom, func_127FB0(0x1F5));
    func_0D25B0(&D_002F8860);
    func_0A7ED0(0x57C, 1);
    func_0A7ED0(0x57D, 1);
    func_0A7ED0(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0A2920();
    if (D_001D411C != 1.0f)
        func_0A29A0(&clip);
    if (D_001D5228 == 2) {
        char amount[0x100];

        func_0A5D28(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0A7F80(0x2B8, &scratch.line, 0.0f);
        func_0A4008(func_0A1EF8(&scratch.line), scratch.line.bottom, func_127FB0(0x234));
        func_0A7F80(0x2B7, &scratch.line, 0.0f);
        if (func_0B55F0() == 0x12)
            func_0A2518(0xFF00C896);
        sprintf(amount, func_127FB0(0x236), D_001D4114);
        func_0A3138(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001D4118) {
        if (D_001D5228 == 2) {
            func_0A7F80(0x2BA, &line, 0.0f);
            if (func_0B55F0() == 0x12)
                func_0A2518(0xFF00C896);
            sprintf(text, D_001E51E0, func_127FB0(0x1EE), D_001D4110 * D_001D4114);
            func_0A3138(line.left, line.bottom, text);
            affordable = D_001C4C2C->money > D_001D4110 * D_001D4114;
        } else {
            func_0A7F80(0x2BA, &line, 0.0f);
            if (func_0B55F0() == 0x12)
                func_0A2518(0xFF00C896);
            sprintf(text, D_001E51E0, func_127FB0(0x1EE), D_001D4110);
            func_0A3138(line.left, line.bottom, text);
            affordable = D_001C4C2C->money > D_001D4110;
        }
    }
    func_0A7F80(0x2B6, &line, 0.0f);
    func_0A6DC8(7, &line, 0xFFFFFFFF);
    func_0A2518(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0A7F80(0x2BB, &line, 0.0f);
    sprintf(text, D_001E51E0, func_127FB0(0x1F4), D_001C4C2C->money);
    func_0A4718(line.right, line.bottom, text);
    func_0A2518(0xFFFFFFFF);
    func_0A7F80(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_022448(entry->item, -1);

        if (D_001D4118) {
            func_0A2528(0);
            func_0A7F80(0x2BD, &scratch.line, 0.0f);
            if (func_0C8E20(entry)) {
                strncpy(text, func_127FB0(0x20C), 0xFF);
                func_127D80(text, 0x40);
                func_0A42C0(func_0A1EF8(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0C8DE0(entry)) {
                func_021E40(D_00201040, text, entry->item, 0xFF);
                func_127D80(text, 0x40);
                func_0A42C0(func_0A1EF8(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0C8E00(entry)) {
                func_021B80(D_00201040, text, entry->item, 4, 0xFF);
                func_127D80(text, 0x40);
                func_0A2518(0xFFFFFF89);
                func_0A2528(0);
                func_0A42C0(func_0A1EF8(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A2518(0xFFFFFFFF);
                func_0A2528(1);
            } else {
                strncpy(text, func_127FB0(info->name), 0xFF);
                func_127D80(text, 0x40);
                func_0A42C0(func_0A1EF8(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A2528(1);
        }
        if (D_001D4118 && D_001D411A) {
            if (D_001D410C) {
                func_0A3138(line.left, line.bottom, func_127FB0(0x1CB));
            } else {
                func_0A3138(line.left, line.bottom, func_127FB0(0x1B8));
                func_0A2518(0xFF6060D0);
                func_0A3138(line.left + 0x12, line.bottom, func_127FB0(0x1CC));
                func_0A2518(0xFFFFFFFF);
            }
        } else {
            func_0A3138(line.left, line.bottom, func_127FB0(0x1B8));
            func_0A2518(0xFF6060D0);
            func_0A3138(line.left + 0x12, line.bottom, func_127FB0(0x1CC));
            func_0A2518(0xFFFFFFFF);
        }
    }
    func_0A7F80(0x2B5, &line, 0.0f);
    func_0A4718(line.right, line.bottom, D_001D5228 == 2 ? func_127FB0(0x218) : func_127FB0(0x1BD));
    func_0A2920();
}
