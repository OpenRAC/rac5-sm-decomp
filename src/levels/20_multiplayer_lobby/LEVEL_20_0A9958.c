/* RAC5 role
 * Symbol: func_0A9958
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
 * Evidence: Same behavior as LEVEL_01:0x0CFD30; func_0B2020 returns the
 *   selected entry of the list, func_01EE10 the item record with name and
 *   description text numbers, D_00104194 with offset 0x1C68 is the money of
 *   the player, and D_00114B38 is the state of the page with 2 as the amount
 *   state.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A9958; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A9958 */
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

extern List D_0019E260;
extern TextBox D_0019E2C8;
extern Entry *D_00114B40;
extern Player *D_00104194;
extern float D_00113A2C;
extern float D_00114B3C;
extern int D_00114B38;
extern unsigned int D_00113A20;
extern unsigned int D_00113A24;
extern unsigned char D_00113A1C;
extern unsigned char D_00113A28;
extern unsigned char D_00113A2A;
extern char D_0012A3A0[];
extern char D_0013BA10[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_081A58(unsigned int color);
extern void func_081A68(unsigned char value);
extern Entry *func_0B2020(List *list);
extern void func_0B2870(List *list);
extern int func_0874F0(unsigned int id, Rect *out, float value);
extern int func_081408(Rect *rect);
extern int func_081438(Rect *rect);
extern int func_081468(Rect *rect);
extern void func_0881E8(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern int func_087440(unsigned int index, int enable);
extern void func_081F10(Rect *rect);
extern void func_081E90(void);
extern void func_087890(int list, unsigned int color, float angle);
extern void func_0AAC28(void);
extern char *func_0E2118(int key);
extern void func_0E1EE8(char *text, unsigned int length);
extern void func_083830(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0A9108(Entry *entry);
extern int func_0A90C8(Entry *entry);
extern int func_0A90E8(Entry *entry);
extern ItemInfo *func_01EE10(unsigned int item, int level);
extern void func_0842B0(TextBox *box);
extern void func_0842E8(TextBox *box);
extern int func_095350(void);
extern void func_083578(short x, short y, char *text);
extern void func_0826A8(short x, short y, char *text);
extern void func_083C88(short x, short y, char *text);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern void func_086338(int index, Rect *rect, unsigned int color);
extern void func_01E838(char *object, char *out, int item, int length);
extern void func_01E578(char *object, char *out, int item, unsigned int kind, int length);

static __inline__ void DrawSprite(int id, int align, int x, int y, float scale_x, float scale_y)
{
    func_0881E8(id, align, x, y, scale_x, scale_y, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0A9958(void)
{
    char text[0x100];
    Rect line;
    Rect clip;
    Scratch scratch;
    Entry *entry;
    int affordable;

    text[0] = 0;
    func_081A58(0xFFFFFFFF);
    entry = func_0B2020(&D_0019E260);
    func_0874F0(0x2C4, &line, 0.0f);
    DrawSprite(0x580, 1, (int)D_00114B3C, func_081438(&line), 1.0f, 1.0f);
    func_087440(0x57C, 0);
    func_087440(0x57D, 0);
    func_087440(0x580, 0);
    func_0874F0(0x2C4, &line, 0.0f);
    clip = line;
    clip.left = 0;
    clip.right = (int)(D_00114B3C - func_081468(&line) * 0.5f) + 3;
    if (D_00113A2C != 1.0f)
        func_081F10(&clip);
    func_087890(0x47, 0xFFFFFFFF, 0.0f);
    if (D_00113A2C == 1.0f)
        func_0AAC28();
    func_0874F0(0x2B9, &line, 0.0f);
    if (entry == 0) {
        func_0874F0(0x2C3, &line, 0.0f);
        strncpy(scratch.text, func_0E2118(0x20F), 0xFF);
        func_0E1EE8(scratch.text, 0x20);
        func_083830(func_081408(&line), line.bottom, scratch.text, 1.2000000476837158f, 1.2000000476837158f);
    }
    if (D_00113A2C == 1.0f && entry != 0) {
        if (func_0A9108(entry)) {
            D_0019E2C8.text = func_0E2118(0x20D);
        } else if (entry->item != 0) {
            ItemInfo *info = func_01EE10(entry->item, -1);

            if (info != 0)
                D_0019E2C8.text = func_0E2118(info->description);
        }
        if (D_00114B40 != entry) {
            func_0842B0(&D_0019E2C8);
            D_00114B40 = entry;
        }
        func_0842E8(&D_0019E2C8);
    }
    if (D_00113A2C != 1.0f)
        func_081F10(&clip);
    func_0874F0(0x2C6, &line, 0.0f);
    if (func_095350() == 0x12)
        func_083578(func_081408(&line), line.bottom, func_0E2118(0x28F));
    else
        func_083578(func_081408(&line), line.bottom, func_0E2118(0x1F5));
    func_0B2870(&D_0019E260);
    func_087440(0x57C, 1);
    func_087440(0x57D, 1);
    func_087440(0x580, 1);
    DrawSprite(0x57D, 1, 0x23, 0x56, 1.0f, -1.0f);
    DrawSprite(0x57D, 0, 0, 0, 1.0f, 1.0f);
    func_081E90();
    if (D_00113A2C != 1.0f)
        func_081F10(&clip);
    if (D_00114B38 == 2) {
        char amount[0x100];

        func_085298(0, 0, 0x1E0, 0x110, 0xB0000000);
        func_0874F0(0x2B8, &scratch.line, 0.0f);
        func_083578(func_081408(&scratch.line), scratch.line.bottom, func_0E2118(0x234));
        func_0874F0(0x2B7, &scratch.line, 0.0f);
        if (func_095350() == 0x12)
            func_081A58(0xFF00C896);
        sprintf(amount, func_0E2118(0x236), D_00113A24);
        func_0826A8(scratch.line.left, scratch.line.bottom, amount);
    }
    affordable = 0;
    if (D_00113A28) {
        if (D_00114B38 == 2) {
            func_0874F0(0x2BA, &line, 0.0f);
            if (func_095350() == 0x12)
                func_081A58(0xFF00C896);
            sprintf(text, D_0012A3A0, func_0E2118(0x1EE), D_00113A20 * D_00113A24);
            func_0826A8(line.left, line.bottom, text);
            affordable = D_00104194->money > D_00113A20 * D_00113A24;
        } else {
            func_0874F0(0x2BA, &line, 0.0f);
            if (func_095350() == 0x12)
                func_081A58(0xFF00C896);
            sprintf(text, D_0012A3A0, func_0E2118(0x1EE), D_00113A20);
            func_0826A8(line.left, line.bottom, text);
            affordable = D_00104194->money > D_00113A20;
        }
    }
    func_0874F0(0x2B6, &line, 0.0f);
    func_086338(7, &line, 0xFFFFFFFF);
    func_081A58(affordable ? 0xFFFFFFFF : 0xFF6060D0);
    func_0874F0(0x2BB, &line, 0.0f);
    sprintf(text, D_0012A3A0, func_0E2118(0x1F4), D_00104194->money);
    func_083C88(line.right, line.bottom, text);
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x2B9, &line, 0.0f);
    if (entry != 0) {
        ItemInfo *info = func_01EE10(entry->item, -1);

        if (D_00113A28) {
            func_081A68(0);
            func_0874F0(0x2BD, &scratch.line, 0.0f);
            if (func_0A9108(entry)) {
                strncpy(text, func_0E2118(0x20C), 0xFF);
                func_0E1EE8(text, 0x40);
                func_083830(func_081408(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0A90C8(entry)) {
                func_01E838(D_0013BA10, text, entry->item, 0xFF);
                func_0E1EE8(text, 0x40);
                func_083830(func_081408(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            } else if (func_0A90E8(entry)) {
                func_01E578(D_0013BA10, text, entry->item, 3, 0xFF);
                func_0E1EE8(text, 0x40);
                func_081A58(0xFFFFFF89);
                func_081A68(0);
                func_083830(func_081408(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
                func_081A58(0xFFFFFFFF);
                func_081A68(1);
            } else {
                strncpy(text, func_0E2118(info->name), 0xFF);
                func_0E1EE8(text, 0x40);
                func_083830(func_081408(&scratch.line), scratch.line.bottom, text, 1.0f, 1.0f);
            }
            func_081A68(1);
        }
        if (D_00113A28 && D_00113A2A) {
            if (D_00113A1C) {
                func_0826A8(line.left, line.bottom, func_0E2118(0x1CB));
            } else {
                func_0826A8(line.left, line.bottom, func_0E2118(0x1B8));
                func_081A58(0xFF6060D0);
                func_0826A8(line.left + 0x12, line.bottom, func_0E2118(0x1CC));
                func_081A58(0xFFFFFFFF);
            }
        } else {
            func_0826A8(line.left, line.bottom, func_0E2118(0x1B8));
            func_081A58(0xFF6060D0);
            func_0826A8(line.left + 0x12, line.bottom, func_0E2118(0x1CC));
            func_081A58(0xFFFFFFFF);
        }
    }
    func_0874F0(0x2B5, &line, 0.0f);
    func_083C88(line.right, line.bottom, D_00114B38 == 2 ? func_0E2118(0x218) : func_0E2118(0x1BD));
    func_081E90();
}
