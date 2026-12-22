/* RAC5 role
 * Symbol: func_0BE270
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
 * Evidence: func_0C6938 returns the selected entry of the list, func_01F4A8
 *   the item record with name and description text numbers, D_0015332C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0BF540 draws the turning model and func_099B10 the scrolling text
 *   box. D_00163928 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BE270; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BE270 */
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

extern List D_00282560;
extern TextBox D_002825C8;
extern Entry *D_00163930;
extern Player *D_0015332C;
extern float D_0016281C;
extern float D_0016392C;
extern int D_00163928;
extern unsigned int D_00162810;
extern unsigned int D_00162814;
extern unsigned char D_0016280C;
extern unsigned char D_00162818;
extern unsigned char D_0016281A;
extern char D_001718E0[];
extern char D_00186D40[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0972B0(unsigned int color);
extern void func_0972C0(unsigned char value);
extern Entry *func_0C6938(List *list);
extern void func_0C7188(List *list);
extern int func_09CD18(unsigned int id, Rect *out, float value);
extern int func_096C90(Rect *rect);
extern int func_096CC0(Rect *rect);
extern int func_096CF0(Rect *rect);
extern void func_09DA10(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_09CC68(unsigned int index, int enable);
extern void func_097738(Rect *rect);
extern void func_0976B8(void);
extern void func_09D0B8(int list, unsigned int color, float angle);
extern void func_0BF540(void);
extern char *func_109980(int key);
extern void func_109750(char *text, unsigned int length);
extern void func_099058(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0BDA20(Entry *entry);
extern int func_0BD9E0(Entry *entry);
extern int func_0BDA00(Entry *entry);
extern ItemInfo *func_01F4A8(unsigned int item, int level);
extern void func_099AD8(TextBox *box);
extern void func_099B10(TextBox *box);
extern int func_0AA1D8(void);
extern void func_098DA0(short x, short y, char *text);
extern void func_097ED0(short x, short y, char *text);
extern void func_0994B0(short x, short y, char *text);
extern void func_09AAC0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09BB60(int index, Rect *rect, unsigned int color);
extern void func_01F008(char *object, char *out, int item, int length);
extern void func_01ED48(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_09DA10(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BE270(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0972B0(0xFFFFFFFF);
    entry = func_0C6938(&D_00282560);
    func_09CD18(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0016392C, func_096CC0(&line), 1.0f, 1.0f);
    func_09CC68(0x57C, 0);
    func_09CC68(0x57D, 0);
    func_09CC68(0x580, 0);
    func_09CD18(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0016392C - func_096CF0(&line) * 0.5f) + 3;
    if (D_0016281C != 1.0f)
        func_097738(&clip);
    func_09D0B8(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0016281C == 1.0f)
        func_0BF540();
    func_09CD18(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_09CD18(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_109980(0x20F), 0xFF);
        func_109750(scratch.text, 0x20);
        func_099058(func_096C90(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0016281C == 1.0f && entry != 0) {
        if (func_0BDA20(entry)) {
            D_002825C8.text = func_109980(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_01F4A8(entry->item, -1);

            if (info != 0)
                D_002825C8.text = func_109980(info->description);
        }
        if (D_00163930 != entry) {
            func_099AD8(&D_002825C8);
            D_00163930 = entry;
        }
        func_099B10(&D_002825C8);
    }
    if (D_0016281C != 1.0f)
        func_097738(&clip);
    func_09CD18(0x2C6, &line, 0.0f);
    if (func_0AA1D8() == 0x12)
        func_098DA0(func_096C90(&line), line.bottom, func_109980(0x28F));
    else
        func_098DA0(func_096C90(&line), line.bottom, func_109980(0x1F5));
    func_0C7188(&D_00282560);
    func_09CC68(0x57C, 1);
    func_09CC68(0x57D, 1);
    func_09CC68(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0976B8();
    if (D_0016281C != 1.0f)
        func_097738(&clip);
    if (D_00163928 == 2) {
        char amount[0x100];

        func_09AAC0(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_09CD18(0x2B8, &scratch.line, 0.0f);
        func_098DA0(func_096C90(&scratch.line), scratch.line.bottom, func_109980(0x234));
        func_09CD18(0x2B7, &scratch.line, 0.0f);
        if (func_0AA1D8() == 0x12)
            func_0972B0(0xFF00C896);
        sprintf(amount, func_109980(0x236), D_00162814);
        func_097ED0(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_00162818) {
        if (D_00163928 == 2) {
            func_09CD18(0x2BA, &line, 0.0f);
            if (func_0AA1D8() == 0x12)
                func_0972B0(0xFF00C896);
            sprintf(text, D_001718E0, func_109980(0x1EE), D_00162810 * D_00162814);
            func_097ED0(line.left, line.bottom, text);
            affordable = D_0015332C->money > D_00162810 * D_00162814;
        } else {
            func_09CD18(0x2BA, &line, 0.0f);
            if (func_0AA1D8() == 0x12)
                func_0972B0(0xFF00C896);
            sprintf(text, D_001718E0, func_109980(0x1EE), D_00162810);
            func_097ED0(line.left, line.bottom, text);
            affordable = D_0015332C->money > D_00162810;
        }
    }
    func_09CD18(0x2B6, &line, 0.0f);
    func_09BB60(7, &line, 0xFFFFFFFF);
    func_0972B0(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_09CD18(0x2BB, &line, 0.0f);
    sprintf(text, D_001718E0, func_109980(0x1F4), D_0015332C->money);
    func_0994B0(line.right, line.bottom, text);
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_01F4A8(entry->item, -1);

        if (D_00162818) {
            func_0972C0(0);
            func_09CD18(0x2BD, &scratch.line, 0.0f);
            if (func_0BDA20(entry)) {
                strncpy(text, func_109980(0x20C), 0xFF);
                func_109750(text, 0x40);
                func_099058(func_096C90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BD9E0(entry)) {
                func_01F008(D_00186D40, text, entry->item, 0xFF);
                func_109750(text, 0x40);
                func_099058(func_096C90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BDA00(entry)) {
                func_01ED48(D_00186D40, text, entry->item, 4, 0xFF);
                func_109750(text, 0x40);
                func_0972B0(0xFFFFFF89);
                func_0972C0(0);
                func_099058(func_096C90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0972B0(0xFFFFFFFF);
                func_0972C0(1);
            } else {
                strncpy(text, func_109980(info->name), 0xFF);
                func_109750(text, 0x40);
                func_099058(func_096C90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0972C0(1);
        }
        if (D_00162818 && D_0016281A) {
            if (D_0016280C) {
                func_097ED0(line.left, line.bottom, func_109980(0x1CB));
            } else {
                func_097ED0(line.left, line.bottom, func_109980(0x1B8));
                func_0972B0(0xFF6060D0);
                func_097ED0(line.left + 0x12, line.bottom, func_109980(0x1CC));
                func_0972B0(0xFFFFFFFF);
            }
        } else {
            func_097ED0(line.left, line.bottom, func_109980(0x1B8));
            func_0972B0(0xFF6060D0);
            func_097ED0(line.left + 0x12, line.bottom, func_109980(0x1CC));
            func_0972B0(0xFFFFFFFF);
        }
    }
    func_09CD18(0x2B5, &line, 0.0f);
    func_0994B0(line.right, line.bottom, D_00163928 == 2 ? func_109980(0x218) : func_109980(0x1BD));
    func_0976B8();
}
