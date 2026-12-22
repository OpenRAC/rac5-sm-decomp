/* RAC5 role
 * Symbol: func_0BED00
 * Name: DrawVendorMenu
 * Kind: descriptive
 * Subsystem: Vendor / Menu
 * Confidence: high
 * Behavior: Draws the vendor menu page of the multiplayer levels. It draws
 *   the item list, clipped while the page still slides in, the turning model
 *   and the description box of the chosen entry once the page is in place, and
 *   restarts the scrolling of the description when the choice changes. It then
 *   draws the buy amount window over a darkened screen in the amount state,
 *   the price for one or several units, the money of the player in white or
 *   red depending on whether it is enough, the name of the item, weapon
 *   upgrade or armour, and the button captions for buying and leaving.
 * Evidence: Same behavior as LEVEL_01:0x0CFD30; func_0C73C8 returns the
 *   selected entry of the list, func_021D50 the item record with name and
 *   description text numbers, D_001A2C34 with offset 0x1C68 is the money of
 *   the player, and D_001B35D8 is the state of the page with 2 as the amount
 *   state.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BED00; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BED00 */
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

extern List D_0027ABA0;
extern TextBox D_0027AC08;
extern Entry *D_001B35E0;
extern Player *D_001A2C34;
extern float D_001B24CC;
extern float D_001B35DC;
extern int D_001B35D8;
extern unsigned int D_001B24C0;
extern unsigned int D_001B24C4;
extern unsigned char D_001B24BC;
extern unsigned char D_001B24C8;
extern unsigned char D_001B24CA;
extern char D_001CA520[];
extern char D_001E4210[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_096BF0(unsigned int color);
extern void func_096C00(unsigned char value);
extern Entry *func_0C73C8(List *list);
extern void func_0C7C18(List *list);
extern int func_09C688(unsigned int id, Rect *out, float value);
extern int func_0965A0(Rect *rect);
extern int func_0965D0(Rect *rect);
extern int func_096600(Rect *rect);
extern void func_09D380(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_09C5D8(unsigned int index, int enable);
extern void func_0970A8(Rect *rect);
extern void func_097028(void);
extern void func_09CA28(int list, unsigned int color, float angle);
extern void func_0BFFD0(void);
extern char *func_10F9D0(int key);
extern void func_10F7A0(char *text, unsigned int length);
extern void func_0989C8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0BE4B0(Entry *entry);
extern int func_0BE470(Entry *entry);
extern int func_0BE490(Entry *entry);
extern ItemInfo *func_021D50(unsigned int item, int level);
extern void func_099448(TextBox *box);
extern void func_099480(TextBox *box);
extern int func_0AA6F8(void);
extern void func_098710(short x, short y, char *text);
extern void func_097840(short x, short y, char *text);
extern void func_098E20(short x, short y, char *text);
extern void func_09A430(short x, short y, short right, short bottom, unsigned int color);
extern void func_09B4D0(int index, Rect *rect, unsigned int color);
extern void func_021760(char *object, char *out, int item, int length);
extern void func_021398(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_09D380(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BED00(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_096BF0(0xFFFFFFFF);
    entry = func_0C73C8(&D_0027ABA0);
    func_09C688(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001B35DC, func_0965D0(&line), 1.0f, 1.0f);
    func_09C5D8(0x57C, 0);
    func_09C5D8(0x57D, 0);
    func_09C5D8(0x580, 0);
    func_09C688(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001B35DC - func_096600(&line) * 0.5f) + 3;
    if (D_001B24CC != 1.0f)
        func_0970A8(&clip);
    func_09CA28(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001B24CC == 1.0f)
        func_0BFFD0();
    func_09C688(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_09C688(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_10F9D0(0x20F), 0xFF);
        func_10F7A0(scratch.text, 0x20);
        func_0989C8(func_0965A0(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001B24CC == 1.0f && entry != 0) {
        if (func_0BE4B0(entry)) {
            D_0027AC08.text = func_10F9D0(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_021D50(entry->item, -1);

            if (info != 0)
                D_0027AC08.text = func_10F9D0(info->description);
        }
        if (D_001B35E0 != entry) {
            func_099448(&D_0027AC08);
            D_001B35E0 = entry;
        }
        func_099480(&D_0027AC08);
    }
    if (D_001B24CC != 1.0f)
        func_0970A8(&clip);
    func_09C688(0x2C6, &line, 0.0f);
    if (func_0AA6F8() == 0x12)
        func_098710(func_0965A0(&line), line.bottom, func_10F9D0(0x28F));
    else
        func_098710(func_0965A0(&line), line.bottom, func_10F9D0(0x1F5));
    func_0C7C18(&D_0027ABA0);
    func_09C5D8(0x57C, 1);
    func_09C5D8(0x57D, 1);
    func_09C5D8(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_097028();
    if (D_001B24CC != 1.0f)
        func_0970A8(&clip);
    if (D_001B35D8 == 2) {
        char amount[0x100];

        func_09A430(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_09C688(0x2B8, &scratch.line, 0.0f);
        func_098710(func_0965A0(&scratch.line), scratch.line.bottom, func_10F9D0(0x234));
        func_09C688(0x2B7, &scratch.line, 0.0f);
        if (func_0AA6F8() == 0x12)
            func_096BF0(0xFF00C896);
        sprintf(amount, func_10F9D0(0x236), D_001B24C4);
        func_097840(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001B24C8) {
        if (D_001B35D8 == 2) {
            func_09C688(0x2BA, &line, 0.0f);
            if (func_0AA6F8() == 0x12)
                func_096BF0(0xFF00C896);
            sprintf(text, D_001CA520, func_10F9D0(0x1EE), D_001B24C0 * D_001B24C4);
            func_097840(line.left, line.bottom, text);
            affordable = D_001A2C34->money > D_001B24C0 * D_001B24C4;
        } else {
            func_09C688(0x2BA, &line, 0.0f);
            if (func_0AA6F8() == 0x12)
                func_096BF0(0xFF00C896);
            sprintf(text, D_001CA520, func_10F9D0(0x1EE), D_001B24C0);
            func_097840(line.left, line.bottom, text);
            affordable = D_001A2C34->money > D_001B24C0;
        }
    }
    func_09C688(0x2B6, &line, 0.0f);
    func_09B4D0(7, &line, 0xFFFFFFFF);
    func_096BF0(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_09C688(0x2BB, &line, 0.0f);
    sprintf(text, D_001CA520, func_10F9D0(0x1F4), D_001A2C34->money);
    func_098E20(line.right, line.bottom, text);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_021D50(entry->item, -1);

        if (D_001B24C8) {
            func_096C00(0);
            func_09C688(0x2BD, &scratch.line, 0.0f);
            if (func_0BE4B0(entry)) {
                strncpy(text, func_10F9D0(0x20C), 0xFF);
                func_10F7A0(text, 0x40);
                func_0989C8(func_0965A0(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BE470(entry)) {
                func_021760(D_001E4210, text, entry->item, 0xFF);
                func_10F7A0(text, 0x40);
                func_0989C8(func_0965A0(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BE490(entry)) {
                func_021398(D_001E4210, text, entry->item, 3, 0xFF);
                func_10F7A0(text, 0x40);
                func_096BF0(0xFFFFFF89);
                func_096C00(0);
                func_0989C8(func_0965A0(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_096BF0(0xFFFFFFFF);
                func_096C00(1);
            } else {
                strncpy(text, func_10F9D0(info->name), 0xFF);
                func_10F7A0(text, 0x40);
                func_0989C8(func_0965A0(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_096C00(1);
        }
        if (D_001B24C8 && D_001B24CA) {
            if (D_001B24BC) {
                func_097840(line.left, line.bottom, func_10F9D0(0x1CB));
            } else {
                func_097840(line.left, line.bottom, func_10F9D0(0x1B8));
                func_096BF0(0xFF6060D0);
                func_097840(line.left + 0x12, line.bottom, func_10F9D0(0x1CC));
                func_096BF0(0xFFFFFFFF);
            }
        } else {
            func_097840(line.left, line.bottom, func_10F9D0(0x1B8));
            func_096BF0(0xFF6060D0);
            func_097840(line.left + 0x12, line.bottom, func_10F9D0(0x1CC));
            func_096BF0(0xFFFFFFFF);
        }
    }
    func_09C688(0x2B5, &line, 0.0f);
    func_098E20(line.right, line.bottom, D_001B35D8 == 2 ? func_10F9D0(0x218) : func_10F9D0(0x1BD));
    func_097028();
}
