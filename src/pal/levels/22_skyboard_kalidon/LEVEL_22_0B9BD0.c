/* RAC5 role
 * Symbol: func_0B9BD0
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
 * Evidence: D_00160A18 holds the gadget ids of the grid, D_00160984 and
 *   D_00160988 the selected column and row and D_00160998 the quick select
 *   ids. func_01F4A8 and func_01F460 return the description and the record of
 *   a gadget for the one in hand of D_00186D40, and func_01ED48 writes its
 *   name. What the tests func_01FD00, func_01FD28, func_01F398 and func_01F560
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BA8E8
 */

/* LEVEL_22.REL:0x0BA8E8 */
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

extern int D_00160984;
extern int D_00160988;
extern int D_0016098C;
extern int D_00160990;
extern int D_00160994;
extern int D_00160998[8];
extern Blend D_001609C8;
extern Blend D_001609F0;
extern int D_00160A18[3][6];
extern Player D_00186D40;

extern int func_09CC68(unsigned int id, int enable);
extern void func_09D0B8(int id, unsigned int color, float v);
extern unsigned int func_0A1138(const Blend *blend);
extern void func_0972A0(unsigned int color);
extern void func_0972B0(unsigned int color);
extern void func_0972C0(int shadow);
extern void func_09DA10(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_09CD18(unsigned int id, Rect *out, float v);
extern int func_096C90(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_0015332C;
extern char *func_109980(int key);
extern void func_099058(short x, short y, char *text, float sx, float sy);
extern void func_098168(short x, short y, char *text, float sx, float sy);
extern void func_099708(short x, short y, char *text, float sx, float sy);
extern void func_098DA0(short x, short y, char *text);
extern int func_01FD00(int gadget, int player);
extern int func_01FD28(int gadget, int player);
extern int func_01F398(unsigned int gadget, int step);
extern long func_01F560(int gadget, int player);
extern GadgetRecord *func_01F460(int gadget, int player);
extern GadgetInfo *func_01F4A8(unsigned int gadget, int player);
extern void func_01ED48(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_1097D0(char *text, unsigned int size);
extern void func_097ED0(short x, short y, char *text);
extern void func_09BB60(int icon, Rect *r, unsigned int color);
extern void func_09AB50(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_09DA10(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_01F460(gadget, player->gadget);
}

void func_0B9BD0(void)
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

    cell = CellId(0x403, D_00160988, D_00160984);
    tab = D_0016098C + D_00160990 * 6 + 0x425;
    gadget = D_00160A18[D_00160988][D_00160984];
    func_09CC68(cell, 0);
    func_09CC68(D_00160994 + 0x414, 0);
    func_09D0B8(0x3F, 0xFFFFFFFF, 0.0f);
    func_09CC68(cell, 1);
    func_09CC68(D_00160994 + 0x414, 1);
    func_0972A0(func_0A1138(&D_001609C8));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x23A, &r, 0.0f);
    if (D_0015332C->language == 12)
        func_099058(func_096C90(&r) + 10, r.bottom, func_109980(0x162C), 0.75f, 0.75f);
    else
        func_099058(func_096C90(&r), r.bottom, func_109980(0x162C), 0.75f, 0.75f);
    func_09CD18(0x268, &r, 0.0f);
    func_098168(r.left, r.bottom, func_109980(0x162B), 0.75f, 0.75f);
    func_09CD18(0x266, &r, 0.0f);
    func_099708(r.right, r.bottom, func_109980(0x15FB), 0.75f, 0.75f);
    func_09CD18(0x265, &r, 0.0f);
    func_098DA0(func_096C90(&r), r.bottom, func_109980(0x15F3));
    if (gadget != 0 && func_01FD00(gadget, -1) && !func_01FD28(gadget, -1)) {
        GadgetRecord *record = Record(&D_00186D40, gadget);
        GadgetInfo *info = func_01F4A8(gadget, -1);

        if (record != 0 && info != 0) {
            func_09CD18(0x267, &r, 0.0f);
            if (func_01F398(gadget, -1)) {
                func_0972B0(0xFFFFFF89);
                func_0972C0(0);
            }
            func_01ED48(&D_00186D40, text, gadget, record->level, 0x80);
            func_1097D0(text, 0x40);
            func_097ED0(r.left, r.bottom, text);
            if (func_01F398(gadget, -1)) {
                func_0972B0(0xFFFFFFFF);
                func_0972C0(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_00160A18[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_01F4A8(gadget, -1);
            if (info == 0 || !func_01FD00(gadget, -1) || func_01FD28(gadget, -1))
                continue;
            func_09CD18(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_00160984 && row == D_00160988)
                color = func_0A1138(&D_001609F0);
            func_09BB60(info->icon, &r, color);
            if (func_01F560(gadget, -1)) {
                record = Record(&D_00186D40, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_09AB50(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_09AB50(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0016098C >= 0) {
        func_09CC68(tab, 1);
        DrawIcon(tab, 2, func_0A1138(&D_001609F0), 1.0f, 1.0f, 0.0f, 0.0f);
        func_09CC68(tab, 0);
    }
    DrawIcon(D_00160994 + 0x414, 2, func_0A1138(&D_001609F0), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_01F4A8(D_00160998[i], -1);

        if (info != 0) {
            func_09CD18(i * 3 + 0x24D, &r, 0.0f);
            func_09BB60(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
