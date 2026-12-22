/* RAC5 role
 * Symbol: func_0B0370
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
 * Evidence: func_0B8A38 returns the selected entry of the list, func_01E9D8
 *   the item record with name and description text numbers, D_00148C2C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0B1640 draws the turning model and func_08BDC8 the scrolling text
 *   box. D_00159228 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B0370, LEVEL_21.REL + 0x0B0370; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B0370 */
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

extern List D_002441E0;
extern TextBox D_00244248;
extern Entry *D_00159230;
extern Player *D_00148C2C;
extern float D_0015811C;
extern float D_0015922C;
extern int D_00159228;
extern unsigned int D_00158110;
extern unsigned int D_00158114;
extern unsigned char D_0015810C;
extern unsigned char D_00158118;
extern unsigned char D_0015811A;
extern char D_00168BE0[];
extern char D_0017D2C0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_089568(unsigned int color);
extern void func_089578(unsigned char value);
extern Entry *func_0B8A38(List *list);
extern void func_0B9288(List *list);
extern int func_08EFD0(unsigned int id, Rect *out, float value);
extern int func_088F48(Rect *rect);
extern int func_088F78(Rect *rect);
extern int func_088FA8(Rect *rect);
extern void func_08FCC8(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_08EF20(unsigned int index, int enable);
extern void func_0899F0(Rect *rect);
extern void func_089970(void);
extern void func_08F370(int list, unsigned int color, float angle);
extern void func_0B1640(void);
extern char *func_0F1378(int key);
extern void func_0F1148(char *text, unsigned int length);
extern void func_08B310(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0AFB20(Entry *entry);
extern int func_0AFAE0(Entry *entry);
extern int func_0AFB00(Entry *entry);
extern ItemInfo *func_01E9D8(unsigned int item, int level);
extern void func_08BD90(TextBox *box);
extern void func_08BDC8(TextBox *box);
extern int func_09C378(void);
extern void func_08B058(short x, short y, char *text);
extern void func_08A188(short x, short y, char *text);
extern void func_08B768(short x, short y, char *text);
extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern void func_08DE18(int index, Rect *rect, unsigned int color);
extern void func_01E550(char *object, char *out, int item, int length);
extern void func_01E290(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_08FCC8(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B0370(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_089568(0xFFFFFFFF);
    entry = func_0B8A38(&D_002441E0);
    func_08EFD0(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0015922C, func_088F78(&line), 1.0f, 1.0f);
    func_08EF20(0x57C, 0);
    func_08EF20(0x57D, 0);
    func_08EF20(0x580, 0);
    func_08EFD0(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0015922C - func_088FA8(&line) * 0.5f) + 3;
    if (D_0015811C != 1.0f)
        func_0899F0(&clip);
    func_08F370(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0015811C == 1.0f)
        func_0B1640();
    func_08EFD0(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_08EFD0(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_0F1378(0x20F), 0xFF);
        func_0F1148(scratch.text, 0x20);
        func_08B310(func_088F48(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0015811C == 1.0f && entry != 0) {
        if (func_0AFB20(entry)) {
            D_00244248.text = func_0F1378(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_01E9D8(entry->item, -1);

            if (info != 0)
                D_00244248.text = func_0F1378(info->description);
        }
        if (D_00159230 != entry) {
            func_08BD90(&D_00244248);
            D_00159230 = entry;
        }
        func_08BDC8(&D_00244248);
    }
    if (D_0015811C != 1.0f)
        func_0899F0(&clip);
    func_08EFD0(0x2C6, &line, 0.0f);
    if (func_09C378() == 0x12)
        func_08B058(func_088F48(&line), line.bottom, func_0F1378(0x28F));
    else
        func_08B058(func_088F48(&line), line.bottom, func_0F1378(0x1F5));
    func_0B9288(&D_002441E0);
    func_08EF20(0x57C, 1);
    func_08EF20(0x57D, 1);
    func_08EF20(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_089970();
    if (D_0015811C != 1.0f)
        func_0899F0(&clip);
    if (D_00159228 == 2) {
        char amount[0x100];

        func_08CD78(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_08EFD0(0x2B8, &scratch.line, 0.0f);
        func_08B058(func_088F48(&scratch.line), scratch.line.bottom, func_0F1378(0x234));
        func_08EFD0(0x2B7, &scratch.line, 0.0f);
        if (func_09C378() == 0x12)
            func_089568(0xFF00C896);
        sprintf(amount, func_0F1378(0x236), D_00158114);
        func_08A188(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_00158118) {
        if (D_00159228 == 2) {
            func_08EFD0(0x2BA, &line, 0.0f);
            if (func_09C378() == 0x12)
                func_089568(0xFF00C896);
            sprintf(text, D_00168BE0, func_0F1378(0x1EE), D_00158110 * D_00158114);
            func_08A188(line.left, line.bottom, text);
            affordable = D_00148C2C->money > D_00158110 * D_00158114;
        } else {
            func_08EFD0(0x2BA, &line, 0.0f);
            if (func_09C378() == 0x12)
                func_089568(0xFF00C896);
            sprintf(text, D_00168BE0, func_0F1378(0x1EE), D_00158110);
            func_08A188(line.left, line.bottom, text);
            affordable = D_00148C2C->money > D_00158110;
        }
    }
    func_08EFD0(0x2B6, &line, 0.0f);
    func_08DE18(7, &line, 0xFFFFFFFF);
    func_089568(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_08EFD0(0x2BB, &line, 0.0f);
    sprintf(text, D_00168BE0, func_0F1378(0x1F4), D_00148C2C->money);
    func_08B768(line.right, line.bottom, text);
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_01E9D8(entry->item, -1);

        if (D_00158118) {
            func_089578(0);
            func_08EFD0(0x2BD, &scratch.line, 0.0f);
            if (func_0AFB20(entry)) {
                strncpy(text, func_0F1378(0x20C), 0xFF);
                func_0F1148(text, 0x40);
                func_08B310(func_088F48(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0AFAE0(entry)) {
                func_01E550(D_0017D2C0, text, entry->item, 0xFF);
                func_0F1148(text, 0x40);
                func_08B310(func_088F48(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0AFB00(entry)) {
                func_01E290(D_0017D2C0, text, entry->item, 4, 0xFF);
                func_0F1148(text, 0x40);
                func_089568(0xFFFFFF89);
                func_089578(0);
                func_08B310(func_088F48(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_089568(0xFFFFFFFF);
                func_089578(1);
            } else {
                strncpy(text, func_0F1378(info->name), 0xFF);
                func_0F1148(text, 0x40);
                func_08B310(func_088F48(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_089578(1);
        }
        if (D_00158118 && D_0015811A) {
            if (D_0015810C) {
                func_08A188(line.left, line.bottom, func_0F1378(0x1CB));
            } else {
                func_08A188(line.left, line.bottom, func_0F1378(0x1B8));
                func_089568(0xFF6060D0);
                func_08A188(line.left + 0x12, line.bottom, func_0F1378(0x1CC));
                func_089568(0xFFFFFFFF);
            }
        } else {
            func_08A188(line.left, line.bottom, func_0F1378(0x1B8));
            func_089568(0xFF6060D0);
            func_08A188(line.left + 0x12, line.bottom, func_0F1378(0x1CC));
            func_089568(0xFFFFFFFF);
        }
    }
    func_08EFD0(0x2B5, &line, 0.0f);
    func_08B768(line.right, line.bottom, D_00159228 == 2 ? func_0F1378(0x218) : func_0F1378(0x1BD));
    func_089970();
}
