/* RAC5 role
 * Symbol: func_0C8938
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
 * Evidence: D_001EB498 holds the gadget ids of the grid, D_001EB404 and
 *   D_001EB408 the selected column and row and D_001EB418 the quick select
 *   ids. func_023968 and func_023920 return the description and the record of
 *   a gadget for the one in hand of D_0021C8C0, and func_022F98 writes its
 *   name. What the tests func_0241C0, func_0241E8, func_023858 and func_023A20
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C96C0
 */

/* LEVEL_09.REL:0x0C96C0 */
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

extern int D_001EB404;
extern int D_001EB408;
extern int D_001EB40C;
extern int D_001EB410;
extern int D_001EB414;
extern int D_001EB418[8];
extern Blend D_001EB448;
extern Blend D_001EB470;
extern int D_001EB498[3][6];
extern Player D_0021C8C0;

extern int func_0AB908(unsigned int id, int enable);
extern void func_0ABD58(int id, unsigned int color, float v);
extern unsigned int func_0AFD68(const Blend *blend);
extern void func_0A5F40(unsigned int color);
extern void func_0A5F50(unsigned int color);
extern void func_0A5F60(int shadow);
extern void func_0AC6B0(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0AB9B8(unsigned int id, Rect *out, float v);
extern int func_0A5930(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001DDDAC;
extern char *func_12B448(int key);
extern void func_0A7CF8(short x, short y, char *text, float sx, float sy);
extern void func_0A6E08(short x, short y, char *text, float sx, float sy);
extern void func_0A83A8(short x, short y, char *text, float sx, float sy);
extern void func_0A7A40(short x, short y, char *text);
extern int func_0241C0(int gadget, int player);
extern int func_0241E8(int gadget, int player);
extern int func_023858(unsigned int gadget, int step);
extern long func_023A20(int gadget, int player);
extern GadgetRecord *func_023920(int gadget, int player);
extern GadgetInfo *func_023968(unsigned int gadget, int player);
extern void func_022F98(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_12B298(char *text, unsigned int size);
extern void func_0A6B70(short x, short y, char *text);
extern void func_0AA800(int icon, Rect *r, unsigned int color);
extern void func_0A97F0(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0AC6B0(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_023920(gadget, player->gadget);
}

void func_0C8938(void)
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

    cell = CellId(0x403, D_001EB408, D_001EB404);
    tab = D_001EB40C + D_001EB410 * 6 + 0x425;
    gadget = D_001EB498[D_001EB408][D_001EB404];
    func_0AB908(cell, 0);
    func_0AB908(D_001EB414 + 0x414, 0);
    func_0ABD58(0x3F, 0xFFFFFFFF, 0.0f);
    func_0AB908(cell, 1);
    func_0AB908(D_001EB414 + 0x414, 1);
    func_0A5F40(func_0AFD68(&D_001EB448));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A5F50(0xFFFFFFFF);
    func_0AB9B8(0x23A, &r, 0.0f);
    if (D_001DDDAC->language == 12)
        func_0A7CF8(func_0A5930(&r) + 10, r.bottom, func_12B448(0x162C), 0.75f, 0.75f);
    else
        func_0A7CF8(func_0A5930(&r), r.bottom, func_12B448(0x162C), 0.75f, 0.75f);
    func_0AB9B8(0x268, &r, 0.0f);
    func_0A6E08(r.left, r.bottom, func_12B448(0x162B), 0.75f, 0.75f);
    func_0AB9B8(0x266, &r, 0.0f);
    func_0A83A8(r.right, r.bottom, func_12B448(0x15FB), 0.75f, 0.75f);
    func_0AB9B8(0x265, &r, 0.0f);
    func_0A7A40(func_0A5930(&r), r.bottom, func_12B448(0x15F3));
    if (gadget != 0 && func_0241C0(gadget, -1) && !func_0241E8(gadget, -1)) {
        GadgetRecord *record = Record(&D_0021C8C0, gadget);
        GadgetInfo *info = func_023968(gadget, -1);

        if (record != 0 && info != 0) {
            func_0AB9B8(0x267, &r, 0.0f);
            if (func_023858(gadget, -1)) {
                func_0A5F50(0xFFFFFF89);
                func_0A5F60(0);
            }
            func_022F98(&D_0021C8C0, text, gadget, record->level, 0x80);
            func_12B298(text, 0x40);
            func_0A6B70(r.left, r.bottom, text);
            if (func_023858(gadget, -1)) {
                func_0A5F50(0xFFFFFFFF);
                func_0A5F60(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_001EB498[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_023968(gadget, -1);
            if (info == 0 || !func_0241C0(gadget, -1) || func_0241E8(gadget, -1))
                continue;
            func_0AB9B8(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_001EB404 && row == D_001EB408)
                color = func_0AFD68(&D_001EB470);
            func_0AA800(info->icon, &r, color);
            if (func_023A20(gadget, -1)) {
                record = Record(&D_0021C8C0, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0A97F0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0A97F0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_001EB40C >= 0) {
        func_0AB908(tab, 1);
        DrawIcon(tab, 2, func_0AFD68(&D_001EB470), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0AB908(tab, 0);
    }
    DrawIcon(D_001EB414 + 0x414, 2, func_0AFD68(&D_001EB470), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_023968(D_001EB418[i], -1);

        if (info != 0) {
            func_0AB9B8(i * 3 + 0x24D, &r, 0.0f);
            func_0AA800(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
