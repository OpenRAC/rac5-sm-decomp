/* RAC5 role
 * Symbol: func_0BF428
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
 * Evidence: Same behavior as LEVEL_01:0x0CFD30; func_0C7AF0 returns the
 *   selected entry of the list, func_022110 the item record with name and
 *   description text numbers, D_001A1AB4 with offset 0x1C68 is the money of
 *   the player, and D_001B2458 is the state of the page with 2 as the amount
 *   state.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0BF428; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0BF428 */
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

extern List D_0027AA20;
extern TextBox D_0027AA88;
extern Entry *D_001B2460;
extern Player *D_001A1AB4;
extern float D_001B134C;
extern float D_001B245C;
extern int D_001B2458;
extern unsigned int D_001B1340;
extern unsigned int D_001B1344;
extern unsigned char D_001B133C;
extern unsigned char D_001B1348;
extern unsigned char D_001B134A;
extern char D_001C9320[];
extern char D_001E4090[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_097360(unsigned int color);
extern void func_097370(unsigned char value);
extern Entry *func_0C7AF0(List *list);
extern void func_0C8340(List *list);
extern int func_09CDF8(unsigned int id, Rect *out, float value);
extern int func_096D10(Rect *rect);
extern int func_096D40(Rect *rect);
extern int func_096D70(Rect *rect);
extern void func_09DAF0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_09CD48(unsigned int index, int enable);
extern void func_097818(Rect *rect);
extern void func_097798(void);
extern void func_09D198(int list, unsigned int color, float angle);
extern void func_0C06F8(void);
extern char *func_10F330(int key);
extern void func_10F100(char *text, unsigned int length);
extern void func_099138(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0BEBD8(Entry *entry);
extern int func_0BEB98(Entry *entry);
extern int func_0BEBB8(Entry *entry);
extern ItemInfo *func_022110(unsigned int item, int level);
extern void func_099BB8(TextBox *box);
extern void func_099BF0(TextBox *box);
extern int func_0AAE20(void);
extern void func_098E80(short x, short y, char *text);
extern void func_097FB0(short x, short y, char *text);
extern void func_099590(short x, short y, char *text);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09BC40(int index, Rect *rect, unsigned int color);
extern void func_021B20(char *object, char *out, int item, int length);
extern void func_021758(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_09DAF0(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BF428(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_097360(0xFFFFFFFF);
    entry = func_0C7AF0(&D_0027AA20);
    func_09CDF8(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_001B245C, func_096D40(&line), 1.0f, 1.0f);
    func_09CD48(0x57C, 0);
    func_09CD48(0x57D, 0);
    func_09CD48(0x580, 0);
    func_09CDF8(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_001B245C - func_096D70(&line) * 0.5f) + 3;
    if (D_001B134C != 1.0f)
        func_097818(&clip);
    func_09D198(0x47, 0xFFFFFFFF, 0.0f);
    if (D_001B134C == 1.0f)
        func_0C06F8();
    func_09CDF8(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_09CDF8(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_10F330(0x20F), 0xFF);
        func_10F100(scratch.text, 0x20);
        func_099138(func_096D10(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_001B134C == 1.0f && entry != 0) {
        if (func_0BEBD8(entry)) {
            D_0027AA88.text = func_10F330(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_022110(entry->item, -1);

            if (info != 0)
                D_0027AA88.text = func_10F330(info->description);
        }
        if (D_001B2460 != entry) {
            func_099BB8(&D_0027AA88);
            D_001B2460 = entry;
        }
        func_099BF0(&D_0027AA88);
    }
    if (D_001B134C != 1.0f)
        func_097818(&clip);
    func_09CDF8(0x2C6, &line, 0.0f);
    if (func_0AAE20() == 0x12)
        func_098E80(func_096D10(&line), line.bottom, func_10F330(0x28F));
    else
        func_098E80(func_096D10(&line), line.bottom, func_10F330(0x1F5));
    func_0C8340(&D_0027AA20);
    func_09CD48(0x57C, 1);
    func_09CD48(0x57D, 1);
    func_09CD48(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_097798();
    if (D_001B134C != 1.0f)
        func_097818(&clip);
    if (D_001B2458 == 2) {
        char amount[0x100];

        func_09ABA0(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_09CDF8(0x2B8, &scratch.line, 0.0f);
        func_098E80(func_096D10(&scratch.line), scratch.line.bottom, func_10F330(0x234));
        func_09CDF8(0x2B7, &scratch.line, 0.0f);
        if (func_0AAE20() == 0x12)
            func_097360(0xFF00C896);
        sprintf(amount, func_10F330(0x236), D_001B1344);
        func_097FB0(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_001B1348) {
        if (D_001B2458 == 2) {
            func_09CDF8(0x2BA, &line, 0.0f);
            if (func_0AAE20() == 0x12)
                func_097360(0xFF00C896);
            sprintf(text, D_001C9320, func_10F330(0x1EE), D_001B1340 * D_001B1344);
            func_097FB0(line.left, line.bottom, text);
            affordable = D_001A1AB4->money > D_001B1340 * D_001B1344;
        } else {
            func_09CDF8(0x2BA, &line, 0.0f);
            if (func_0AAE20() == 0x12)
                func_097360(0xFF00C896);
            sprintf(text, D_001C9320, func_10F330(0x1EE), D_001B1340);
            func_097FB0(line.left, line.bottom, text);
            affordable = D_001A1AB4->money > D_001B1340;
        }
    }
    func_09CDF8(0x2B6, &line, 0.0f);
    func_09BC40(7, &line, 0xFFFFFFFF);
    func_097360(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_09CDF8(0x2BB, &line, 0.0f);
    sprintf(text, D_001C9320, func_10F330(0x1F4), D_001A1AB4->money);
    func_099590(line.right, line.bottom, text);
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_022110(entry->item, -1);

        if (D_001B1348) {
            func_097370(0);
            func_09CDF8(0x2BD, &scratch.line, 0.0f);
            if (func_0BEBD8(entry)) {
                strncpy(text, func_10F330(0x20C), 0xFF);
                func_10F100(text, 0x40);
                func_099138(func_096D10(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BEB98(entry)) {
                func_021B20(D_001E4090, text, entry->item, 0xFF);
                func_10F100(text, 0x40);
                func_099138(func_096D10(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0BEBB8(entry)) {
                func_021758(D_001E4090, text, entry->item, 3, 0xFF);
                func_10F100(text, 0x40);
                func_097360(0xFFFFFF89);
                func_097370(0);
                func_099138(func_096D10(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_097360(0xFFFFFFFF);
                func_097370(1);
            } else {
                strncpy(text, func_10F330(info->name), 0xFF);
                func_10F100(text, 0x40);
                func_099138(func_096D10(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_097370(1);
        }
        if (D_001B1348 && D_001B134A) {
            if (D_001B133C) {
                func_097FB0(line.left, line.bottom, func_10F330(0x1CB));
            } else {
                func_097FB0(line.left, line.bottom, func_10F330(0x1B8));
                func_097360(0xFF6060D0);
                func_097FB0(line.left + 0x12, line.bottom, func_10F330(0x1CC));
                func_097360(0xFFFFFFFF);
            }
        } else {
            func_097FB0(line.left, line.bottom, func_10F330(0x1B8));
            func_097360(0xFF6060D0);
            func_097FB0(line.left + 0x12, line.bottom, func_10F330(0x1CC));
            func_097360(0xFFFFFFFF);
        }
    }
    func_09CDF8(0x2B5, &line, 0.0f);
    func_099590(line.right, line.bottom, D_001B2458 == 2 ? func_10F330(0x218) : func_10F330(0x1BD));
    func_097798();
}
