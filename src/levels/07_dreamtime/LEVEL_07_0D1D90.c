/* RAC5 role
 * Symbol: func_0D1D90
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
 * Evidence: func_0DA458 returns the selected entry of the list, func_024C38
 *   the item record with name and description text numbers, D_002082AC with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0D3060 draws the turning model and func_0AD500 the scrolling text
 *   box. D_002188A8 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D1D90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D1D90 */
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

extern List D_003422A0;
extern TextBox D_00342308;
extern Entry *D_002188B0;
extern Player *D_002082AC;
extern float D_0021779C;
extern float D_002188AC;
extern int D_002188A8;
extern unsigned int D_00217790;
extern unsigned int D_00217794;
extern unsigned char D_0021778C;
extern unsigned char D_00217798;
extern unsigned char D_0021779A;
extern char D_00229160[];
extern char D_0024AA40[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0AACA0(unsigned int color);
extern void func_0AACB0(unsigned char value);
extern Entry *func_0DA458(List *list);
extern void func_0DACA8(List *list);
extern int func_0B0708(unsigned int id, Rect *out, float value);
extern int func_0AA680(Rect *rect);
extern int func_0AA6B0(Rect *rect);
extern int func_0AA6E0(Rect *rect);
extern void func_0B1400(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0B0658(unsigned int index, int enable);
extern void func_0AB128(Rect *rect);
extern void func_0AB0A8(void);
extern void func_0B0AA8(int list, unsigned int color, float angle);
extern void func_0D3060(void);
extern char *func_1354B0(int key);
extern void func_135280(char *text, unsigned int length);
extern void func_0ACA48(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0D1540(Entry *entry);
extern int func_0D1500(Entry *entry);
extern int func_0D1520(Entry *entry);
extern ItemInfo *func_024C38(unsigned int item, int level);
extern void func_0AD4C8(TextBox *box);
extern void func_0AD500(TextBox *box);
extern int func_0BDD90(void);
extern void func_0AC790(short x, short y, char *text);
extern void func_0AB8C0(short x, short y, char *text);
extern void func_0ACEA0(short x, short y, char *text);
extern void func_0AE4B0(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AF550(int index, Rect *rect, unsigned int color);
extern void func_024630(char *object, char *out, int item, int length);
extern void func_024268(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0B1400(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0D1D90(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0AACA0(0xFFFFFFFF);
    entry = func_0DA458(&D_003422A0);
    func_0B0708(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_002188AC, func_0AA6B0(&line), 1.0f, 1.0f);
    func_0B0658(0x57C, 0);
    func_0B0658(0x57D, 0);
    func_0B0658(0x580, 0);
    func_0B0708(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_002188AC - func_0AA6E0(&line) * 0.5f) + 3;
    if (D_0021779C != 1.0f)
        func_0AB128(&clip);
    func_0B0AA8(0x47, 0xFFFFFFFF, 0.0f);
    if (D_0021779C == 1.0f)
        func_0D3060();
    func_0B0708(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0B0708(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_1354B0(0x20F), 0xFF);
        func_135280(scratch.text, 0x20);
        func_0ACA48(func_0AA680(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_0021779C == 1.0f && entry != 0) {
        if (func_0D1540(entry)) {
            D_00342308.text = func_1354B0(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_024C38(entry->item, -1);

            if (info != 0)
                D_00342308.text = func_1354B0(info->description);
        }
        if (D_002188B0 != entry) {
            func_0AD4C8(&D_00342308);
            D_002188B0 = entry;
        }
        func_0AD500(&D_00342308);
    }
    if (D_0021779C != 1.0f)
        func_0AB128(&clip);
    func_0B0708(0x2C6, &line, 0.0f);
    if (func_0BDD90() == 0x12)
        func_0AC790(func_0AA680(&line), line.bottom, func_1354B0(0x28F));
    else
        func_0AC790(func_0AA680(&line), line.bottom, func_1354B0(0x1F5));
    func_0DACA8(&D_003422A0);
    func_0B0658(0x57C, 1);
    func_0B0658(0x57D, 1);
    func_0B0658(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0AB0A8();
    if (D_0021779C != 1.0f)
        func_0AB128(&clip);
    if (D_002188A8 == 2) {
        char amount[0x100];

        func_0AE4B0(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0B0708(0x2B8, &scratch.line, 0.0f);
        func_0AC790(func_0AA680(&scratch.line), scratch.line.bottom, func_1354B0(0x234));
        func_0B0708(0x2B7, &scratch.line, 0.0f);
        if (func_0BDD90() == 0x12)
            func_0AACA0(0xFF00C896);
        sprintf(amount, func_1354B0(0x236), D_00217794);
        func_0AB8C0(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_00217798) {
        if (D_002188A8 == 2) {
            func_0B0708(0x2BA, &line, 0.0f);
            if (func_0BDD90() == 0x12)
                func_0AACA0(0xFF00C896);
            sprintf(text, D_00229160, func_1354B0(0x1EE), D_00217790 * D_00217794);
            func_0AB8C0(line.left, line.bottom, text);
            affordable = D_002082AC->money > D_00217790 * D_00217794;
        } else {
            func_0B0708(0x2BA, &line, 0.0f);
            if (func_0BDD90() == 0x12)
                func_0AACA0(0xFF00C896);
            sprintf(text, D_00229160, func_1354B0(0x1EE), D_00217790);
            func_0AB8C0(line.left, line.bottom, text);
            affordable = D_002082AC->money > D_00217790;
        }
    }
    func_0B0708(0x2B6, &line, 0.0f);
    func_0AF550(7, &line, 0xFFFFFFFF);
    func_0AACA0(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0B0708(0x2BB, &line, 0.0f);
    sprintf(text, D_00229160, func_1354B0(0x1F4), D_002082AC->money);
    func_0ACEA0(line.right, line.bottom, text);
    func_0AACA0(0xFFFFFFFF);
    func_0B0708(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_024C38(entry->item, -1);

        if (D_00217798) {
            func_0AACB0(0);
            func_0B0708(0x2BD, &scratch.line, 0.0f);
            if (func_0D1540(entry)) {
                strncpy(text, func_1354B0(0x20C), 0xFF);
                func_135280(text, 0x40);
                func_0ACA48(func_0AA680(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D1500(entry)) {
                func_024630(D_0024AA40, text, entry->item, 0xFF);
                func_135280(text, 0x40);
                func_0ACA48(func_0AA680(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0D1520(entry)) {
                func_024268(D_0024AA40, text, entry->item, 4, 0xFF);
                func_135280(text, 0x40);
                func_0AACA0(0xFFFFFF89);
                func_0AACB0(0);
                func_0ACA48(func_0AA680(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0AACA0(0xFFFFFFFF);
                func_0AACB0(1);
            } else {
                strncpy(text, func_1354B0(info->name), 0xFF);
                func_135280(text, 0x40);
                func_0ACA48(func_0AA680(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0AACB0(1);
        }
        if (D_00217798 && D_0021779A) {
            if (D_0021778C) {
                func_0AB8C0(line.left, line.bottom, func_1354B0(0x1CB));
            } else {
                func_0AB8C0(line.left, line.bottom, func_1354B0(0x1B8));
                func_0AACA0(0xFF6060D0);
                func_0AB8C0(line.left + 0x12, line.bottom, func_1354B0(0x1CC));
                func_0AACA0(0xFFFFFFFF);
            }
        } else {
            func_0AB8C0(line.left, line.bottom, func_1354B0(0x1B8));
            func_0AACA0(0xFF6060D0);
            func_0AB8C0(line.left + 0x12, line.bottom, func_1354B0(0x1CC));
            func_0AACA0(0xFFFFFFFF);
        }
    }
    func_0B0708(0x2B5, &line, 0.0f);
    func_0ACEA0(line.right, line.bottom, D_002188A8 == 2 ? func_1354B0(0x218) : func_1354B0(0x1BD));
    func_0AB0A8();
}
