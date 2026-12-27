/* RAC5 role
 * Symbol: func_0D6630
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
 * Evidence: D_0024A558 holds the gadget ids of the grid, D_0024A4C4 and
 *   D_0024A4C8 the selected column and row and D_0024A4D8 the quick select
 *   ids. func_024EF0 and func_024EA8 return the description and the record of
 *   a gadget for the one in hand of D_002843D0, and func_024520 writes its
 *   name. What the tests func_025748, func_025770, func_024DE0 and func_024FA8
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D73B8
 */

/* LEVEL_08.REL:0x0D73B8 */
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

extern int D_0024A4C4;
extern int D_0024A4C8;
extern int D_0024A4CC;
extern int D_0024A4D0;
extern int D_0024A4D4;
extern int D_0024A4D8[8];
extern Blend D_0024A508;
extern Blend D_0024A530;
extern int D_0024A558[3][6];
extern Player D_002843D0;

extern int func_0B8F90(unsigned int id, int enable);
extern void func_0B93E0(int id, unsigned int color, float v);
extern unsigned int func_0BD750(const Blend *blend);
extern void func_0B35C8(unsigned int color);
extern void func_0B35D8(unsigned int color);
extern void func_0B35E8(int shadow);
extern void func_0B9D38(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0B9040(unsigned int id, Rect *out, float v);
extern int func_0B2F78(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_0023CB2C;
extern char *func_1439E8(int key);
extern void func_0B5380(short x, short y, char *text, float sx, float sy);
extern void func_0B4490(short x, short y, char *text, float sx, float sy);
extern void func_0B5A30(short x, short y, char *text, float sx, float sy);
extern void func_0B50C8(short x, short y, char *text);
extern int func_025748(int gadget, int player);
extern int func_025770(int gadget, int player);
extern int func_024DE0(unsigned int gadget, int step);
extern long func_024FA8(int gadget, int player);
extern GadgetRecord *func_024EA8(int gadget, int player);
extern GadgetInfo *func_024EF0(unsigned int gadget, int player);
extern void func_024520(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_143838(char *text, unsigned int size);
extern void func_0B41F8(short x, short y, char *text);
extern void func_0B7E88(int icon, Rect *r, unsigned int color);
extern void func_0B6E78(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B9D38(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_024EA8(gadget, player->gadget);
}

void func_0D6630(void)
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

    cell = CellId(0x403, D_0024A4C8, D_0024A4C4);
    tab = D_0024A4CC + D_0024A4D0 * 6 + 0x425;
    gadget = D_0024A558[D_0024A4C8][D_0024A4C4];
    func_0B8F90(cell, 0);
    func_0B8F90(D_0024A4D4 + 0x414, 0);
    func_0B93E0(0x3F, 0xFFFFFFFF, 0.0f);
    func_0B8F90(cell, 1);
    func_0B8F90(D_0024A4D4 + 0x414, 1);
    func_0B35C8(func_0BD750(&D_0024A508));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x23A, &r, 0.0f);
    if (D_0023CB2C->language == 12)
        func_0B5380(func_0B2F78(&r) + 10, r.bottom, func_1439E8(0x162C), 0.75f, 0.75f);
    else
        func_0B5380(func_0B2F78(&r), r.bottom, func_1439E8(0x162C), 0.75f, 0.75f);
    func_0B9040(0x268, &r, 0.0f);
    func_0B4490(r.left, r.bottom, func_1439E8(0x162B), 0.75f, 0.75f);
    func_0B9040(0x266, &r, 0.0f);
    func_0B5A30(r.right, r.bottom, func_1439E8(0x15FB), 0.75f, 0.75f);
    func_0B9040(0x265, &r, 0.0f);
    func_0B50C8(func_0B2F78(&r), r.bottom, func_1439E8(0x15F3));
    if (gadget != 0 && func_025748(gadget, -1) && !func_025770(gadget, -1)) {
        GadgetRecord *record = Record(&D_002843D0, gadget);
        GadgetInfo *info = func_024EF0(gadget, -1);

        if (record != 0 && info != 0) {
            func_0B9040(0x267, &r, 0.0f);
            if (func_024DE0(gadget, -1)) {
                func_0B35D8(0xFFFFFF89);
                func_0B35E8(0);
            }
            func_024520(&D_002843D0, text, gadget, record->level, 0x80);
            func_143838(text, 0x40);
            func_0B41F8(r.left, r.bottom, text);
            if (func_024DE0(gadget, -1)) {
                func_0B35D8(0xFFFFFFFF);
                func_0B35E8(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_0024A558[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_024EF0(gadget, -1);
            if (info == 0 || !func_025748(gadget, -1) || func_025770(gadget, -1))
                continue;
            func_0B9040(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_0024A4C4 && row == D_0024A4C8)
                color = func_0BD750(&D_0024A530);
            func_0B7E88(info->icon, &r, color);
            if (func_024FA8(gadget, -1)) {
                record = Record(&D_002843D0, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0B6E78(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0B6E78(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0024A4CC >= 0) {
        func_0B8F90(tab, 1);
        DrawIcon(tab, 2, func_0BD750(&D_0024A530), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0B8F90(tab, 0);
    }
    DrawIcon(D_0024A4D4 + 0x414, 2, func_0BD750(&D_0024A530), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_024EF0(D_0024A4D8[i], -1);

        if (info != 0) {
            func_0B9040(i * 3 + 0x24D, &r, 0.0f);
            func_0B7E88(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
