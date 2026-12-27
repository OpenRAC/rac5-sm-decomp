/* RAC5 role
 * Symbol: func_0C4FD0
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
 * Evidence: D_001D2318 holds the gadget ids of the grid, D_001D2284 and
 *   D_001D2288 the selected column and row and D_001D2298 the quick select
 *   ids. func_022448 and func_022400 return the description and the record of
 *   a gadget for the one in hand of D_00201040, and func_021B80 writes its
 *   name. What the tests func_022CA0, func_022CC8, func_022338 and func_022500
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C5CF8
 */

/* LEVEL_24.REL:0x0C5CF8 */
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

extern int D_001D2284;
extern int D_001D2288;
extern int D_001D228C;
extern int D_001D2290;
extern int D_001D2294;
extern int D_001D2298[8];
extern Blend D_001D22C8;
extern Blend D_001D22F0;
extern int D_001D2318[3][6];
extern Player D_00201040;

extern int func_0A7ED0(unsigned int id, int enable);
extern void func_0A8320(int id, unsigned int color, float v);
extern unsigned int func_0AC330(const Blend *blend);
extern void func_0A2508(unsigned int color);
extern void func_0A2518(unsigned int color);
extern void func_0A2528(int shadow);
extern void func_0A8C78(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0A7F80(unsigned int id, Rect *out, float v);
extern int func_0A1EF8(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001C4C2C;
extern char *func_127FB0(int key);
extern void func_0A42C0(short x, short y, char *text, float sx, float sy);
extern void func_0A33D0(short x, short y, char *text, float sx, float sy);
extern void func_0A4970(short x, short y, char *text, float sx, float sy);
extern void func_0A4008(short x, short y, char *text);
extern int func_022CA0(int gadget, int player);
extern int func_022CC8(int gadget, int player);
extern int func_022338(unsigned int gadget, int step);
extern long func_022500(int gadget, int player);
extern GadgetRecord *func_022400(int gadget, int player);
extern GadgetInfo *func_022448(unsigned int gadget, int player);
extern void func_021B80(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_127E00(char *text, unsigned int size);
extern void func_0A3138(short x, short y, char *text);
extern void func_0A6DC8(int icon, Rect *r, unsigned int color);
extern void func_0A5DB8(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0A8C78(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_022400(gadget, player->gadget);
}

void func_0C4FD0(void)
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

    cell = CellId(0x403, D_001D2288, D_001D2284);
    tab = D_001D228C + D_001D2290 * 6 + 0x425;
    gadget = D_001D2318[D_001D2288][D_001D2284];
    func_0A7ED0(cell, 0);
    func_0A7ED0(D_001D2294 + 0x414, 0);
    func_0A8320(0x3F, 0xFFFFFFFF, 0.0f);
    func_0A7ED0(cell, 1);
    func_0A7ED0(D_001D2294 + 0x414, 1);
    func_0A2508(func_0AC330(&D_001D22C8));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A2518(0xFFFFFFFF);
    func_0A7F80(0x23A, &r, 0.0f);
    if (D_001C4C2C->language == 12)
        func_0A42C0(func_0A1EF8(&r) + 10, r.bottom, func_127FB0(0x162C), 0.75f, 0.75f);
    else
        func_0A42C0(func_0A1EF8(&r), r.bottom, func_127FB0(0x162C), 0.75f, 0.75f);
    func_0A7F80(0x268, &r, 0.0f);
    func_0A33D0(r.left, r.bottom, func_127FB0(0x162B), 0.75f, 0.75f);
    func_0A7F80(0x266, &r, 0.0f);
    func_0A4970(r.right, r.bottom, func_127FB0(0x15FB), 0.75f, 0.75f);
    func_0A7F80(0x265, &r, 0.0f);
    func_0A4008(func_0A1EF8(&r), r.bottom, func_127FB0(0x15F3));
    if (gadget != 0 && func_022CA0(gadget, -1) && !func_022CC8(gadget, -1)) {
        GadgetRecord *record = Record(&D_00201040, gadget);
        GadgetInfo *info = func_022448(gadget, -1);

        if (record != 0 && info != 0) {
            func_0A7F80(0x267, &r, 0.0f);
            if (func_022338(gadget, -1)) {
                func_0A2518(0xFFFFFF89);
                func_0A2528(0);
            }
            func_021B80(&D_00201040, text, gadget, record->level, 0x80);
            func_127E00(text, 0x40);
            func_0A3138(r.left, r.bottom, text);
            if (func_022338(gadget, -1)) {
                func_0A2518(0xFFFFFFFF);
                func_0A2528(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_001D2318[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_022448(gadget, -1);
            if (info == 0 || !func_022CA0(gadget, -1) || func_022CC8(gadget, -1))
                continue;
            func_0A7F80(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_001D2284 && row == D_001D2288)
                color = func_0AC330(&D_001D22F0);
            func_0A6DC8(info->icon, &r, color);
            if (func_022500(gadget, -1)) {
                record = Record(&D_00201040, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0A5DB8(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0A5DB8(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_001D228C >= 0) {
        func_0A7ED0(tab, 1);
        DrawIcon(tab, 2, func_0AC330(&D_001D22F0), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0A7ED0(tab, 0);
    }
    DrawIcon(D_001D2294 + 0x414, 2, func_0AC330(&D_001D22F0), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_022448(D_001D2298[i], -1);

        if (info != 0) {
            func_0A7F80(i * 3 + 0x24D, &r, 0.0f);
            func_0A6DC8(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
