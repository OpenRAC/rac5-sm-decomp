/* RAC5 role
 * Symbol: func_0D2018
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
 * Evidence: D_00216658 holds the gadget ids of the grid, D_002165C4 and
 *   D_002165C8 the selected column and row and D_002165D8 the quick select
 *   ids. func_024FD0 and func_024F88 return the description and the record of
 *   a gadget for the one in hand of D_0024C650, and func_024768 writes its
 *   name. What the tests func_025828, func_025850, func_024EC0 and func_025088
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D2DA0
 */

/* LEVEL_02.REL:0x0D2DA0 */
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

extern int D_002165C4;
extern int D_002165C8;
extern int D_002165CC;
extern int D_002165D0;
extern int D_002165D4;
extern int D_002165D8[8];
extern Blend D_00216608;
extern Blend D_00216630;
extern int D_00216658[3][6];
extern Player D_0024C650;

extern int func_0B4F68(unsigned int id, int enable);
extern void func_0B53B8(int id, unsigned int color, float v);
extern unsigned int func_0B93C8(const Blend *blend);
extern void func_0AF5A0(unsigned int color);
extern void func_0AF5B0(unsigned int color);
extern void func_0AF5C0(int shadow);
extern void func_0B5D10(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0B5018(unsigned int id, Rect *out, float v);
extern int func_0AEF90(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_00208C2C;
extern char *func_138860(int key);
extern void func_0B1358(short x, short y, char *text, float sx, float sy);
extern void func_0B0468(short x, short y, char *text, float sx, float sy);
extern void func_0B1A08(short x, short y, char *text, float sx, float sy);
extern void func_0B10A0(short x, short y, char *text);
extern int func_025828(int gadget, int player);
extern int func_025850(int gadget, int player);
extern int func_024EC0(unsigned int gadget, int step);
extern long func_025088(int gadget, int player);
extern GadgetRecord *func_024F88(int gadget, int player);
extern GadgetInfo *func_024FD0(unsigned int gadget, int player);
extern void func_024768(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_1386B0(char *text, unsigned int size);
extern void func_0B01D0(short x, short y, char *text);
extern void func_0B3E60(int icon, Rect *r, unsigned int color);
extern void func_0B2E50(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B5D10(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_024F88(gadget, player->gadget);
}

void func_0D2018(void)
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

    cell = CellId(0x403, D_002165C8, D_002165C4);
    tab = D_002165CC + D_002165D0 * 6 + 0x425;
    gadget = D_00216658[D_002165C8][D_002165C4];
    func_0B4F68(cell, 0);
    func_0B4F68(D_002165D4 + 0x414, 0);
    func_0B53B8(0x3F, 0xFFFFFFFF, 0.0f);
    func_0B4F68(cell, 1);
    func_0B4F68(D_002165D4 + 0x414, 1);
    func_0AF5A0(func_0B93C8(&D_00216608));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AF5B0(0xFFFFFFFF);
    func_0B5018(0x23A, &r, 0.0f);
    if (D_00208C2C->language == 12)
        func_0B1358(func_0AEF90(&r) + 10, r.bottom, func_138860(0x162C), 0.75f, 0.75f);
    else
        func_0B1358(func_0AEF90(&r), r.bottom, func_138860(0x162C), 0.75f, 0.75f);
    func_0B5018(0x268, &r, 0.0f);
    func_0B0468(r.left, r.bottom, func_138860(0x162B), 0.75f, 0.75f);
    func_0B5018(0x266, &r, 0.0f);
    func_0B1A08(r.right, r.bottom, func_138860(0x15FB), 0.75f, 0.75f);
    func_0B5018(0x265, &r, 0.0f);
    func_0B10A0(func_0AEF90(&r), r.bottom, func_138860(0x15F3));
    if (gadget != 0 && func_025828(gadget, -1) && !func_025850(gadget, -1)) {
        GadgetRecord *record = Record(&D_0024C650, gadget);
        GadgetInfo *info = func_024FD0(gadget, -1);

        if (record != 0 && info != 0) {
            func_0B5018(0x267, &r, 0.0f);
            if (func_024EC0(gadget, -1)) {
                func_0AF5B0(0xFFFFFF89);
                func_0AF5C0(0);
            }
            func_024768(&D_0024C650, text, gadget, record->level, 0x80);
            func_1386B0(text, 0x40);
            func_0B01D0(r.left, r.bottom, text);
            if (func_024EC0(gadget, -1)) {
                func_0AF5B0(0xFFFFFFFF);
                func_0AF5C0(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_00216658[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_024FD0(gadget, -1);
            if (info == 0 || !func_025828(gadget, -1) || func_025850(gadget, -1))
                continue;
            func_0B5018(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_002165C4 && row == D_002165C8)
                color = func_0B93C8(&D_00216630);
            func_0B3E60(info->icon, &r, color);
            if (func_025088(gadget, -1)) {
                record = Record(&D_0024C650, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0B2E50(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0B2E50(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_002165CC >= 0) {
        func_0B4F68(tab, 1);
        DrawIcon(tab, 2, func_0B93C8(&D_00216630), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0B4F68(tab, 0);
    }
    DrawIcon(D_002165D4 + 0x414, 2, func_0B93C8(&D_00216630), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_024FD0(D_002165D8[i], -1);

        if (info != 0) {
            func_0B5018(i * 3 + 0x24D, &r, 0.0f);
            func_0B3E60(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
