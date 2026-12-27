/* RAC5 role
 * Symbol: func_0ABCD0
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
 * Evidence: D_00156318 holds the gadget ids of the grid, D_00156284 and
 *   D_00156288 the selected column and row and D_00156298 the quick select
 *   ids. func_01E9D8 and func_01E990 return the description and the record of
 *   a gadget for the one in hand of D_0017D2C0, and func_01E290 writes its
 *   name. What the tests func_01F230, func_01F258, func_01E8C8 and func_01EA90
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0AC9A8, LEVEL_21.REL + 0x0AC9A8
 */

/* LEVEL_15.REL:0x0AC9A8 */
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

extern int D_00156284;
extern int D_00156288;
extern int D_0015628C;
extern int D_00156290;
extern int D_00156294;
extern int D_00156298[8];
extern Blend D_001562C8;
extern Blend D_001562F0;
extern int D_00156318[3][6];
extern Player D_0017D2C0;

extern int func_08EF20(unsigned int id, int enable);
extern void func_08F370(int id, unsigned int color, float v);
extern unsigned int func_093380(const Blend *blend);
extern void func_089558(unsigned int color);
extern void func_089568(unsigned int color);
extern void func_089578(int shadow);
extern void func_08FCC8(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_08EFD0(unsigned int id, Rect *out, float v);
extern int func_088F48(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_00148C2C;
extern char *func_0F1378(int key);
extern void func_08B310(short x, short y, char *text, float sx, float sy);
extern void func_08A420(short x, short y, char *text, float sx, float sy);
extern void func_08B9C0(short x, short y, char *text, float sx, float sy);
extern void func_08B058(short x, short y, char *text);
extern int func_01F230(int gadget, int player);
extern int func_01F258(int gadget, int player);
extern int func_01E8C8(unsigned int gadget, int step);
extern long func_01EA90(int gadget, int player);
extern GadgetRecord *func_01E990(int gadget, int player);
extern GadgetInfo *func_01E9D8(unsigned int gadget, int player);
extern void func_01E290(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_0F11C8(char *text, unsigned int size);
extern void func_08A188(short x, short y, char *text);
extern void func_08DE18(int icon, Rect *r, unsigned int color);
extern void func_08CE08(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_08FCC8(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_01E990(gadget, player->gadget);
}

void func_0ABCD0(void)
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

    cell = CellId(0x403, D_00156288, D_00156284);
    tab = D_0015628C + D_00156290 * 6 + 0x425;
    gadget = D_00156318[D_00156288][D_00156284];
    func_08EF20(cell, 0);
    func_08EF20(D_00156294 + 0x414, 0);
    func_08F370(0x3F, 0xFFFFFFFF, 0.0f);
    func_08EF20(cell, 1);
    func_08EF20(D_00156294 + 0x414, 1);
    func_089558(func_093380(&D_001562C8));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x23A, &r, 0.0f);
    if (D_00148C2C->language == 12)
        func_08B310(func_088F48(&r) + 10, r.bottom, func_0F1378(0x162C), 0.75f, 0.75f);
    else
        func_08B310(func_088F48(&r), r.bottom, func_0F1378(0x162C), 0.75f, 0.75f);
    func_08EFD0(0x268, &r, 0.0f);
    func_08A420(r.left, r.bottom, func_0F1378(0x162B), 0.75f, 0.75f);
    func_08EFD0(0x266, &r, 0.0f);
    func_08B9C0(r.right, r.bottom, func_0F1378(0x15FB), 0.75f, 0.75f);
    func_08EFD0(0x265, &r, 0.0f);
    func_08B058(func_088F48(&r), r.bottom, func_0F1378(0x15F3));
    if (gadget != 0 && func_01F230(gadget, -1) && !func_01F258(gadget, -1)) {
        GadgetRecord *record = Record(&D_0017D2C0, gadget);
        GadgetInfo *info = func_01E9D8(gadget, -1);

        if (record != 0 && info != 0) {
            func_08EFD0(0x267, &r, 0.0f);
            if (func_01E8C8(gadget, -1)) {
                func_089568(0xFFFFFF89);
                func_089578(0);
            }
            func_01E290(&D_0017D2C0, text, gadget, record->level, 0x80);
            func_0F11C8(text, 0x40);
            func_08A188(r.left, r.bottom, text);
            if (func_01E8C8(gadget, -1)) {
                func_089568(0xFFFFFFFF);
                func_089578(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_00156318[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_01E9D8(gadget, -1);
            if (info == 0 || !func_01F230(gadget, -1) || func_01F258(gadget, -1))
                continue;
            func_08EFD0(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_00156284 && row == D_00156288)
                color = func_093380(&D_001562F0);
            func_08DE18(info->icon, &r, color);
            if (func_01EA90(gadget, -1)) {
                record = Record(&D_0017D2C0, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_08CE08(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_08CE08(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0015628C >= 0) {
        func_08EF20(tab, 1);
        DrawIcon(tab, 2, func_093380(&D_001562F0), 1.0f, 1.0f, 0.0f, 0.0f);
        func_08EF20(tab, 0);
    }
    DrawIcon(D_00156294 + 0x414, 2, func_093380(&D_001562F0), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_01E9D8(D_00156298[i], -1);

        if (info != 0) {
            func_08EFD0(i * 3 + 0x24D, &r, 0.0f);
            func_08DE18(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
