/* RAC5 role
 * Symbol: func_0DACD8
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
 * Evidence: func_0E33C8 returns the selected entry of the list, func_024EF0
 *   the item record with name and description text numbers, D_0023CB2C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0DBFA8 draws the turning model and func_0B5E38 the scrolling text
 *   box. D_0024D468 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DACD8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DACD8 */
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

extern List D_0037BC20;
extern TextBox D_0037BC88;
extern Entry *D_0024D470;
extern Player *D_0023CB2C;
extern float D_0024C35C;
extern float D_0024D46C;
extern int D_0024D468;
extern unsigned int D_0024C350;
extern unsigned int D_0024C354;
extern unsigned char D_0024C34C;
extern unsigned char D_0024C358;
extern unsigned char D_0024C35A;
extern char D_0025E0E0[];
extern char D_002843D0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0B35D8(unsigned int color);
extern void func_0B35E8(unsigned char value);
extern Entry *func_0E33C8(List *list);
extern void func_0E3C18(List *list);
extern int func_0B9040(unsigned int id, Rect *out, float value);
extern int func_0B2F78(Rect *rect);
extern int func_0B2FA8(Rect *rect);
extern int func_0B2FD8(Rect *rect);
extern void func_0B9D38(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0B8F90(unsigned int index, int enable);
extern void func_0B3A60(Rect *rect);
extern void func_0B39E0(void);
extern void func_0B93E0(int list, unsigned int color, float angle);
extern void func_0DBFA8(void);
extern char *func_1439E8(int key);
extern void func_1437B8(char *text, unsigned int length);
extern void func_0B5380(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0DA488(Entry *entry);
extern int func_0DA448(Entry *entry);
extern int func_0DA468(Entry *entry);
extern ItemInfo *func_024EF0(unsigned int item, int level);
extern void func_0B5E00(TextBox *box);
extern void func_0B5E38(TextBox *box);
extern int func_0C6C50(void);
extern void func_0B50C8(short x, short y, char *text);
extern void func_0B41F8(short x, short y, char *text);
extern void func_0B57D8(short x, short y, char *text);
extern void func_0B6DE8(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B7E88(int index, Rect *rect, unsigned int color);
extern void func_0248E8(char *object, char *out, int item, int length);
extern void func_024520(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0B9D38(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0DACD8(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0B35D8(0xFFFFFFFF);
    entry = func_0E33C8(&D_0037BC20);
    func_0B9040(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0024D46C, func_0B2FA8(&line), 1.0f, 1.0f);
    func_0B8F90(0x57C, 0);
    func_0B8F90(0x57D, 0);
    func_0B8F90(0x580, 0);
    func_0B9040(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0024D46C - func_0B2FD8(&line) * 0.5f) + 3;
    if (D_0024C35C != 1.0f)
        func_0B3A60(&clip);
    func_0B93E0(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0024C35C == 1.0f)
        func_0DBFA8();
    func_0B9040(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0B9040(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_1439E8(0x20F), 0xFF);
        func_1437B8(scratch.text, 0x20);
        func_0B5380(func_0B2F78(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0024C35C == 1.0f && entry != 0) {
        if (func_0DA488(entry)) {
            D_0037BC88.text = func_1439E8(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_024EF0(entry->item, -1);

            if (info != 0)
                D_0037BC88.text = func_1439E8(info->description);
        }
        if (D_0024D470 != entry) {
            func_0B5E00(&D_0037BC88);
            D_0024D470 = entry;
        }
        func_0B5E38(&D_0037BC88);
    }
    if (D_0024C35C != 1.0f)
        func_0B3A60(&clip);
    func_0B9040(0x2C6, &line, 0.0f);
    if (func_0C6C50() == 0x12)
        func_0B50C8(func_0B2F78(&line), line.bottom, func_1439E8(0x28F));
    else
        func_0B50C8(func_0B2F78(&line), line.bottom, func_1439E8(0x1F5));
    func_0E3C18(&D_0037BC20);
    func_0B8F90(0x57C, 1);
    func_0B8F90(0x57D, 1);
    func_0B8F90(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0B39E0();
    if (D_0024C35C != 1.0f)
        func_0B3A60(&clip);
    if (D_0024D468 == 2) {
        char amount[0x100];

        func_0B6DE8(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0B9040(0x2B8, &scratch.line, 0.0f);
        func_0B50C8(func_0B2F78(&scratch.line), scratch.line.bottom, func_1439E8(0x234));
        func_0B9040(0x2B7, &scratch.line, 0.0f);
        if (func_0C6C50() == 0x12)
            func_0B35D8(0xFF00C896);
        sprintf(amount, func_1439E8(0x236), D_0024C354);
        func_0B41F8(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_0024C358) {
        if (D_0024D468 == 2) {
            func_0B9040(0x2BA, &line, 0.0f);
            if (func_0C6C50() == 0x12)
                func_0B35D8(0xFF00C896);
            sprintf(text, D_0025E0E0, func_1439E8(0x1EE), D_0024C350 * D_0024C354);
            func_0B41F8(line.left, line.bottom, text);
            affordable = D_0023CB2C->money > D_0024C350 * D_0024C354;
        } else {
            func_0B9040(0x2BA, &line, 0.0f);
            if (func_0C6C50() == 0x12)
                func_0B35D8(0xFF00C896);
            sprintf(text, D_0025E0E0, func_1439E8(0x1EE), D_0024C350);
            func_0B41F8(line.left, line.bottom, text);
            affordable = D_0023CB2C->money > D_0024C350;
        }
    }
    func_0B9040(0x2B6, &line, 0.0f);
    func_0B7E88(7, &line, 0xFFFFFFFF);
    func_0B35D8(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0B9040(0x2BB, &line, 0.0f);
    sprintf(text, D_0025E0E0, func_1439E8(0x1F4), D_0023CB2C->money);
    func_0B57D8(line.right, line.bottom, text);
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_024EF0(entry->item, -1);

        if (D_0024C358) {
            func_0B35E8(0);
            func_0B9040(0x2BD, &scratch.line, 0.0f);
            if (func_0DA488(entry)) {
                strncpy(text, func_1439E8(0x20C), 0xFF);
                func_1437B8(text, 0x40);
                func_0B5380(func_0B2F78(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0DA448(entry)) {
                func_0248E8(D_002843D0, text, entry->item, 0xFF);
                func_1437B8(text, 0x40);
                func_0B5380(func_0B2F78(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0DA468(entry)) {
                func_024520(D_002843D0, text, entry->item, 4, 0xFF);
                func_1437B8(text, 0x40);
                func_0B35D8(0xFFFFFF89);
                func_0B35E8(0);
                func_0B5380(func_0B2F78(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0B35D8(0xFFFFFFFF);
                func_0B35E8(1);
            } else {
                strncpy(text, func_1439E8(info->name), 0xFF);
                func_1437B8(text, 0x40);
                func_0B5380(func_0B2F78(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0B35E8(1);
        }
        if (D_0024C358 && D_0024C35A) {
            if (D_0024C34C) {
                func_0B41F8(line.left, line.bottom, func_1439E8(0x1CB));
            } else {
                func_0B41F8(line.left, line.bottom, func_1439E8(0x1B8));
                func_0B35D8(0xFF6060D0);
                func_0B41F8(line.left + 0x12, line.bottom, func_1439E8(0x1CC));
                func_0B35D8(0xFFFFFFFF);
            }
        } else {
            func_0B41F8(line.left, line.bottom, func_1439E8(0x1B8));
            func_0B35D8(0xFF6060D0);
            func_0B41F8(line.left + 0x12, line.bottom, func_1439E8(0x1CC));
            func_0B35D8(0xFFFFFFFF);
        }
    }
    func_0B9040(0x2B5, &line, 0.0f);
    func_0B57D8(line.right, line.bottom, D_0024D468 == 2 ? func_1439E8(0x218) : func_1439E8(0x1BD));
    func_0B39E0();
}
