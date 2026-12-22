/* RAC5 role
 * Symbol: func_0D66C0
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
 * Evidence: func_0DED88 returns the selected entry of the list, func_024FD0
 *   the item record with name and description text numbers, D_00208C2C with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0D7990 draws the turning model and func_0B1E10 the scrolling text
 *   box. D_00219568 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D66C0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D66C0 */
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

extern List D_00343EA0;
extern TextBox D_00343F08;
extern Entry *D_00219570;
extern Player *D_00208C2C;
extern float D_0021845C;
extern float D_0021956C;
extern int D_00219568;
extern unsigned int D_00218450;
extern unsigned int D_00218454;
extern unsigned char D_0021844C;
extern unsigned char D_00218458;
extern unsigned char D_0021845A;
extern char D_002293E0[];
extern char D_0024C650[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0AF5B0(unsigned int color);
extern void func_0AF5C0(unsigned char value);
extern Entry *func_0DED88(List *list);
extern void func_0DF5D8(List *list);
extern int func_0B5018(unsigned int id, Rect *out, float value);
extern int func_0AEF90(Rect *rect);
extern int func_0AEFC0(Rect *rect);
extern int func_0AEFF0(Rect *rect);
extern void func_0B5D10(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0B4F68(unsigned int index, int enable);
extern void func_0AFA38(Rect *rect);
extern void func_0AF9B8(void);
extern void func_0B53B8(int list, unsigned int color, float angle);
extern void func_0D7990(void);
extern char *func_138860(int key);
extern void func_138630(char *text, unsigned int length);
extern void func_0B1358(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0D5E70(Entry *entry);
extern int func_0D5E30(Entry *entry);
extern int func_0D5E50(Entry *entry);
extern ItemInfo *func_024FD0(unsigned int item, int level);
extern void func_0B1DD8(TextBox *box);
extern void func_0B1E10(TextBox *box);
extern int func_0C2640(void);
extern void func_0B10A0(short x, short y, char *text);
extern void func_0B01D0(short x, short y, char *text);
extern void func_0B17B0(short x, short y, char *text);
extern void func_0B2DC0(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B3E60(int index, Rect *rect, unsigned int color);
extern void func_024B30(char *object, char *out, int item, int length);
extern void func_024768(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0B5D10(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0D66C0(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0AF5B0(0xFFFFFFFF);
    entry = func_0DED88(&D_00343EA0);
    func_0B5018(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_0021956C, func_0AEFC0(&line), 1.0f, 1.0f);
    func_0B4F68(0x57C, 0);
    func_0B4F68(0x57D, 0);
    func_0B4F68(0x580, 0);
    func_0B5018(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_0021956C - func_0AEFF0(&line) * 0.5f) + 3;
    if (D_0021845C != 1.0f)
        func_0AFA38(&clip);
    func_0B53B8(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0021845C == 1.0f)
        func_0D7990();
    func_0B5018(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0B5018(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_138860(0x20F), 0xFF);
        func_138630(scratch.text, 0x20);
        func_0B1358(func_0AEF90(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0021845C == 1.0f && entry != 0) {
        if (func_0D5E70(entry)) {
            D_00343F08.text = func_138860(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_024FD0(entry->item, -1);

            if (info != 0)
                D_00343F08.text = func_138860(info->description);
        }
        if (D_00219570 != entry) {
            func_0B1DD8(&D_00343F08);
            D_00219570 = entry;
        }
        func_0B1E10(&D_00343F08);
    }
    if (D_0021845C != 1.0f)
        func_0AFA38(&clip);
    func_0B5018(0x2C6, &line, 0.0f);
    if (func_0C2640() == 0x12)
        func_0B10A0(func_0AEF90(&line), line.bottom, func_138860(0x28F));
    else
        func_0B10A0(func_0AEF90(&line), line.bottom, func_138860(0x1F5));
    func_0DF5D8(&D_00343EA0);
    func_0B4F68(0x57C, 1);
    func_0B4F68(0x57D, 1);
    func_0B4F68(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0AF9B8();
    if (D_0021845C != 1.0f)
        func_0AFA38(&clip);
    if (D_00219568 == 2) {
        char amount[0x100];

        func_0B2DC0(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0B5018(0x2B8, &scratch.line, 0.0f);
        func_0B10A0(func_0AEF90(&scratch.line), scratch.line.bottom, func_138860(0x234));
        func_0B5018(0x2B7, &scratch.line, 0.0f);
        if (func_0C2640() == 0x12)
            func_0AF5B0(0xFF00C896);
        sprintf(amount, func_138860(0x236), D_00218454);
        func_0B01D0(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_00218458) {
        if (D_00219568 == 2) {
            func_0B5018(0x2BA, &line, 0.0f);
            if (func_0C2640() == 0x12)
                func_0AF5B0(0xFF00C896);
            sprintf(text, D_002293E0, func_138860(0x1EE), D_00218450 * D_00218454);
            func_0B01D0(line.left, line.bottom, text);
            affordable = D_00208C2C->money > D_00218450 * D_00218454;
        } else {
            func_0B5018(0x2BA, &line, 0.0f);
            if (func_0C2640() == 0x12)
                func_0AF5B0(0xFF00C896);
            sprintf(text, D_002293E0, func_138860(0x1EE), D_00218450);
            func_0B01D0(line.left, line.bottom, text);
            affordable = D_00208C2C->money > D_00218450;
        }
    }
    func_0B5018(0x2B6, &line, 0.0f);
    func_0B3E60(7, &line, 0xFFFFFFFF);
    func_0AF5B0(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0B5018(0x2BB, &line, 0.0f);
    sprintf(text, D_002293E0, func_138860(0x1F4), D_00208C2C->money);
    func_0B17B0(line.right, line.bottom, text);
    func_0AF5B0(0xFFFFFFFF);
    func_0B5018(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_024FD0(entry->item, -1);

        if (D_00218458) {
            func_0AF5C0(0);
            func_0B5018(0x2BD, &scratch.line, 0.0f);
            if (func_0D5E70(entry)) {
                strncpy(text, func_138860(0x20C), 0xFF);
                func_138630(text, 0x40);
                func_0B1358(func_0AEF90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D5E30(entry)) {
                func_024B30(D_0024C650, text, entry->item, 0xFF);
                func_138630(text, 0x40);
                func_0B1358(func_0AEF90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D5E50(entry)) {
                func_024768(D_0024C650, text, entry->item, 4, 0xFF);
                func_138630(text, 0x40);
                func_0AF5B0(0xFFFFFF89);
                func_0AF5C0(0);
                func_0B1358(func_0AEF90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0AF5B0(0xFFFFFFFF);
                func_0AF5C0(1);
            } else {
                strncpy(text, func_138860(info->name), 0xFF);
                func_138630(text, 0x40);
                func_0B1358(func_0AEF90(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0AF5C0(1);
        }
        if (D_00218458 && D_0021845A) {
            if (D_0021844C) {
                func_0B01D0(line.left, line.bottom, func_138860(0x1CB));
            } else {
                func_0B01D0(line.left, line.bottom, func_138860(0x1B8));
                func_0AF5B0(0xFF6060D0);
                func_0B01D0(line.left + 0x12, line.bottom, func_138860(0x1CC));
                func_0AF5B0(0xFFFFFFFF);
            }
        } else {
            func_0B01D0(line.left, line.bottom, func_138860(0x1B8));
            func_0AF5B0(0xFF6060D0);
            func_0B01D0(line.left + 0x12, line.bottom, func_138860(0x1CC));
            func_0AF5B0(0xFFFFFFFF);
        }
    }
    func_0B5018(0x2B5, &line, 0.0f);
    func_0B17B0(line.right, line.bottom, D_00219568 == 2 ? func_138860(0x218) : func_138860(0x1BD));
    func_0AF9B8();
}
