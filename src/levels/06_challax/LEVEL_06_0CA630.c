/* RAC5 role
 * Symbol: func_0CA630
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
 * Evidence: func_0D2CF8 returns the selected entry of the list, func_022D78
 *   the item record with name and description text numbers, D_001E2EAC with
 *   offset 0x1C68 is the money of the player as in other vendor functions,
 *   func_0CB900 draws the turning model and func_0A5CD0 the scrolling text
 *   box. D_001F34A8 is the state of the page with 2 as the amount state; the
 *   meaning of the entry kinds comes only from the three test functions.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CA630; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CA630 */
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

extern List D_00319720;
extern TextBox D_00319788;
extern Entry *D_001F34B0;
extern Player *D_001E2EAC;
extern float D_001F239C;
extern float D_001F34AC;
extern int D_001F34A8;
extern unsigned int D_001F2390;
extern unsigned int D_001F2394;
extern unsigned char D_001F238C;
extern unsigned char D_001F2398;
extern unsigned char D_001F239A;
extern char D_002032E0[];
extern char D_00221EC0[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0A3470(unsigned int color);
extern void func_0A3480(unsigned char value);
extern Entry *func_0D2CF8(List *list);
extern void func_0D3548(List *list);
extern int func_0A8ED8(unsigned int id, Rect *out, float value);
extern int func_0A2E50(Rect *rect);
extern int func_0A2E80(Rect *rect);
extern int func_0A2EB0(Rect *rect);
extern void func_0A9BD0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_0A8E28(unsigned int index, int enable);
extern void func_0A38F8(Rect *rect);
extern void func_0A3878(void);
extern void func_0A9278(int list, unsigned int color, float angle);
extern void func_0CB900(void);
extern char *func_128B80(int key);
extern void func_128950(char *text, unsigned int length);
extern void func_0A5218(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0C9DE0(Entry *entry);
extern int func_0C9DA0(Entry *entry);
extern int func_0C9DC0(Entry *entry);
extern ItemInfo *func_022D78(unsigned int item, int level);
extern void func_0A5C98(TextBox *box);
extern void func_0A5CD0(TextBox *box);
extern int func_0B6630(void);
extern void func_0A4F60(short x, short y, char *text);
extern void func_0A4090(short x, short y, char *text);
extern void func_0A5670(short x, short y, char *text);
extern void func_0A6C80(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A7D20(int index, Rect *rect, unsigned int color);
extern void func_022770(char *object, char *out, int item, int length);
extern void func_0223A8(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0A9BD0(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0CA630(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_0A3470(0xFFFFFFFF);
    entry = func_0D2CF8(&D_00319720);
    func_0A8ED8(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001F34AC, func_0A2E80(&line), 1.0f, 1.0f);
    func_0A8E28(0x57C, 0);
    func_0A8E28(0x57D, 0);
    func_0A8E28(0x580, 0);
    func_0A8ED8(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001F34AC - func_0A2EB0(&line) * 0.5f) + 3;
    if (D_001F239C != 1.0f)
        func_0A38F8(&clip);
    func_0A9278(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001F239C == 1.0f)
        func_0CB900();
    func_0A8ED8(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0A8ED8(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_128B80(0x20F), 0xFF);
        func_128950(scratch.text, 0x20);
        func_0A5218(func_0A2E50(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001F239C == 1.0f && entry != 0) {
        if (func_0C9DE0(entry)) {
            D_00319788.text = func_128B80(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_022D78(entry->item, -1);

            if (info != 0)
                D_00319788.text = func_128B80(info->description);
        }
        if (D_001F34B0 != entry) {
            func_0A5C98(&D_00319788);
            D_001F34B0 = entry;
        }
        func_0A5CD0(&D_00319788);
    }
    if (D_001F239C != 1.0f)
        func_0A38F8(&clip);
    func_0A8ED8(0x2C6, &line, 0.0f);
    if (func_0B6630() == 0x12)
        func_0A4F60(func_0A2E50(&line), line.bottom, func_128B80(0x28F));
    else
        func_0A4F60(func_0A2E50(&line), line.bottom, func_128B80(0x1F5));
    func_0D3548(&D_00319720);
    func_0A8E28(0x57C, 1);
    func_0A8E28(0x57D, 1);
    func_0A8E28(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_0A3878();
    if (D_001F239C != 1.0f)
        func_0A38F8(&clip);
    if (D_001F34A8 == 2) {
        char amount[0x100];

        func_0A6C80(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0A8ED8(0x2B8, &scratch.line, 0.0f);
        func_0A4F60(func_0A2E50(&scratch.line), scratch.line.bottom, func_128B80(0x234));
        func_0A8ED8(0x2B7, &scratch.line, 0.0f);
        if (func_0B6630() == 0x12)
            func_0A3470(0xFF00C896);
        sprintf(amount, func_128B80(0x236), D_001F2394);
        func_0A4090(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001F2398) {
        if (D_001F34A8 == 2) {
            func_0A8ED8(0x2BA, &line, 0.0f);
            if (func_0B6630() == 0x12)
                func_0A3470(0xFF00C896);
            sprintf(text, D_002032E0, func_128B80(0x1EE), D_001F2390 * D_001F2394);
            func_0A4090(line.left, line.bottom, text);
            affordable = D_001E2EAC->money > D_001F2390 * D_001F2394;
        } else {
            func_0A8ED8(0x2BA, &line, 0.0f);
            if (func_0B6630() == 0x12)
                func_0A3470(0xFF00C896);
            sprintf(text, D_002032E0, func_128B80(0x1EE), D_001F2390);
            func_0A4090(line.left, line.bottom, text);
            affordable = D_001E2EAC->money > D_001F2390;
        }
    }
    func_0A8ED8(0x2B6, &line, 0.0f);
    func_0A7D20(7, &line, 0xFFFFFFFF);
    func_0A3470(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0A8ED8(0x2BB, &line, 0.0f);
    sprintf(text, D_002032E0, func_128B80(0x1F4), D_001E2EAC->money);
    func_0A5670(line.right, line.bottom, text);
    func_0A3470(0xFFFFFFFF);
    func_0A8ED8(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_022D78(entry->item, -1);

        if (D_001F2398) {
            func_0A3480(0);
            func_0A8ED8(0x2BD, &scratch.line, 0.0f);
            if (func_0C9DE0(entry)) {
                strncpy(text, func_128B80(0x20C), 0xFF);
                func_128950(text, 0x40);
                func_0A5218(func_0A2E50(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0C9DA0(entry)) {
                func_022770(D_00221EC0, text, entry->item, 0xFF);
                func_128950(text, 0x40);
                func_0A5218(func_0A2E50(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0C9DC0(entry)) {
                func_0223A8(D_00221EC0, text, entry->item, 4, 0xFF);
                func_128950(text, 0x40);
                func_0A3470(0xFFFFFF89);
                func_0A3480(0);
                func_0A5218(func_0A2E50(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_0A3470(0xFFFFFFFF);
                func_0A3480(1);
            } else {
                strncpy(text, func_128B80(info->name), 0xFF);
                func_128950(text, 0x40);
                func_0A5218(func_0A2E50(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_0A3480(1);
        }
        if (D_001F2398 && D_001F239A) {
            if (D_001F238C) {
                func_0A4090(line.left, line.bottom, func_128B80(0x1CB));
            } else {
                func_0A4090(line.left, line.bottom, func_128B80(0x1B8));
                func_0A3470(0xFF6060D0);
                func_0A4090(line.left + 0x12, line.bottom, func_128B80(0x1CC));
                func_0A3470(0xFFFFFFFF);
            }
        } else {
            func_0A4090(line.left, line.bottom, func_128B80(0x1B8));
            func_0A3470(0xFF6060D0);
            func_0A4090(line.left + 0x12, line.bottom, func_128B80(0x1CC));
            func_0A3470(0xFFFFFFFF);
        }
    }
    func_0A8ED8(0x2B5, &line, 0.0f);
    func_0A5670(line.right, line.bottom, D_001F34A8 == 2 ? func_128B80(0x218) : func_128B80(0x1BD));
    func_0A3878();
}
