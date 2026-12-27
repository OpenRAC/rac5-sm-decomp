/* RAC5 role
 * Symbol: func_0BA660
 * Name: DrawGadgetGridPage
 * Kind: descriptive
 * Subsystem: HUD / Gadget page
 * Confidence: high
 * Behavior: Draws the page with the gadget grid. It redraws the frames of
 *   the selected cell and of the current page, writes the captions, and for
 *   the selected gadget its name with level, in another color when it is
 *   marked. Then it draws an icon for every owned gadget of the three by six
 *   grid with a bar of experience or a full bar under it, highlights the
 *   selected tab and draws the eight quick select icons.
 * Evidence: D_001B06C8 holds the gadget ids of the grid, D_001B0634 and
 *   D_001B0638 the selected column and row and D_001B0648 the quick select
 *   ids. func_021D50 and func_021D08 return the description and the record of
 *   a gadget for the one in hand of D_001E4210, and func_021398 writes its
 *   name. What the tests func_0224D0, func_0224F8, func_021BE8 and func_021E08
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BB358
 */

/* LEVEL_19.REL:0x0BB358 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad00[0x18];
    int icon;
    char pad1C[4];
    unsigned int needed;
} GadgetInfo;

typedef struct {
    char pad00[0x3C];
    unsigned int level;
    char pad40[4];
    unsigned int experience;
} GadgetRecord;

typedef struct {
    char pad00[0xF8];
    int gadget;
} Player;

typedef struct {
    char pad00[0x414];
} Page;

typedef struct {
    int w00;
} Blend;

extern int D_001B0634;
extern int D_001B0638;
extern int D_001B063C;
extern int D_001B0640;
extern int D_001B0644;
extern int D_001B0648[8];
extern Blend D_001B0678;
extern Blend D_001B06A0;
extern int D_001B06C8[3][6];
extern Player D_001E4210;

extern int func_09C5D8(unsigned int id, int enable);
extern void func_09CA28(int id, unsigned int color, float v);
extern unsigned int func_0A0CB0(const Blend *blend);
extern void func_096BE0(unsigned int color);
extern void func_096BF0(unsigned int color);
extern void func_096C00(int shadow);
extern void func_09D380(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_09C688(unsigned int id, Rect *out, float v);
extern int func_0965A0(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001A2C34;
extern char *func_10F9D0(int key);
extern void func_0989C8(short x, short y, char *text, float sx, float sy);
extern void func_097AD8(short x, short y, char *text, float sx, float sy);
extern void func_099078(short x, short y, char *text, float sx, float sy);
extern void func_098710(short x, short y, char *text);
extern int func_0224D0(int gadget, int player);
extern int func_0224F8(int gadget, int player);
extern int func_021BE8(unsigned int gadget, int step);
extern long func_021E08(int gadget, int player);
extern GadgetRecord *func_021D08(int gadget, int player);
extern GadgetInfo *func_021D50(unsigned int gadget, int player);
extern void func_021398(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_10F820(char *text, unsigned int size);
extern void func_097840(short x, short y, char *text);
extern void func_09B4D0(int icon, Rect *r, unsigned int color);
extern void func_09A4C0(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_09D380(id, mode, 0, 0, sx, sy, z, color, angle);
}

static inline const short *Clamp(const short *value, const short *low, const short *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static inline int CellId(int first, int row, int column)
{
    int base = row * 6 + first;

    return column + base;
}

static inline GadgetRecord *Record(const Player *player, int gadget)
{
    return func_021D08(gadget, player->gadget);
}

void func_0BA660(void)
{
    Rect r;
    char text[0x80];
    short width;
    struct {
        short value;
    } low, high;
    unsigned int row;
    unsigned int column;
    unsigned int i;
    int gadget;
    int cell;
    int tab;
    unsigned int color;

    cell = CellId(0x403, D_001B0638, D_001B0634);
    tab = D_001B063C + D_001B0640 * 6 + 0x425;
    gadget = D_001B06C8[D_001B0638][D_001B0634];
    func_09C5D8(cell, 0);
    func_09C5D8(D_001B0644 + 0x414, 0);
    func_09CA28(0x3F, 0xFFFFFFFF, 0.0f);
    func_09C5D8(cell, 1);
    func_09C5D8(D_001B0644 + 0x414, 1);
    func_096BE0(func_0A0CB0(&D_001B0678));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x23A, &r, 0.0f);
    if (D_001A2C34->language == 12)
        func_0989C8(func_0965A0(&r) + 10, r.bottom, func_10F9D0(0x162C), 0.75f, 0.75f);
    else
        func_0989C8(func_0965A0(&r), r.bottom, func_10F9D0(0x162C), 0.75f, 0.75f);
    func_09C688(0x268, &r, 0.0f);
    func_097AD8(r.left, r.bottom, func_10F9D0(0x162B), 0.75f, 0.75f);
    func_09C688(0x266, &r, 0.0f);
    func_099078(r.right, r.bottom, func_10F9D0(0x15FB), 0.75f, 0.75f);
    func_09C688(0x265, &r, 0.0f);
    func_098710(func_0965A0(&r), r.bottom, func_10F9D0(0x15F3));
    if (gadget != 0 && func_0224D0(gadget, -1) && !func_0224F8(gadget, -1)) {
        GadgetRecord *record = Record(&D_001E4210, gadget);
        GadgetInfo *info = func_021D50(gadget, -1);

        if (record != 0 && info != 0) {
            func_09C688(0x267, &r, 0.0f);
            if (func_021BE8(gadget, -1)) {
                func_096BF0(0xFFFFFF89);
                func_096C00(0);
            }
            func_021398(&D_001E4210, text, gadget, record->level, 0x80);
            func_10F820(text, 0x40);
            func_097840(r.left, r.bottom, text);
            if (func_021BE8(gadget, -1)) {
                func_096BF0(0xFFFFFFFF);
                func_096C00(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_001B06C8[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_021D50(gadget, -1);
            if (info == 0 || !func_0224D0(gadget, -1) || func_0224F8(gadget, -1))
                continue;
            func_09C688(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_001B0634 && row == D_001B0638)
                color = func_0A0CB0(&D_001B06A0);
            func_09B4D0(info->icon, &r, color);
            if (func_021E08(gadget, -1)) {
                record = Record(&D_001E4210, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_09A4C0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_09A4C0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_001B063C >= 0) {
        func_09C5D8(tab, 1);
        DrawIcon(tab, 2, func_0A0CB0(&D_001B06A0), 1.0f, 1.0f, 0.0f, 0.0f);
        func_09C5D8(tab, 0);
    }
    DrawIcon(D_001B0644 + 0x414, 2, func_0A0CB0(&D_001B06A0), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_021D50(D_001B0648[i], -1);

        if (info != 0) {
            func_09C688(i * 3 + 0x24D, &r, 0.0f);
            func_09B4D0(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
