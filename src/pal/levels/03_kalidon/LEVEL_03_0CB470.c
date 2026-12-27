/* RAC5 role
 * Symbol: func_0CB470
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
 * Evidence: D_00219D18 holds the gadget ids of the grid, D_00219C84 and
 *   D_00219C88 the selected column and row and D_00219C98 the quick select
 *   ids. func_024540 and func_0244F8 return the description and the record of
 *   a gadget for the one in hand of D_0024FFC0, and func_023B70 writes its
 *   name. What the tests func_024D98, func_024DC0, func_024430 and func_0245F8
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CC1F8
 */

/* LEVEL_03.REL:0x0CC1F8 */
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

extern int D_00219C84;
extern int D_00219C88;
extern int D_00219C8C;
extern int D_00219C90;
extern int D_00219C94;
extern int D_00219C98[8];
extern Blend D_00219CC8;
extern Blend D_00219CF0;
extern int D_00219D18[3][6];
extern Player D_0024FFC0;

extern int func_0AE3D8(unsigned int id, int enable);
extern void func_0AE828(int id, unsigned int color, float v);
extern unsigned int func_0B28A0(const Blend *blend);
extern void func_0A8A10(unsigned int color);
extern void func_0A8A20(unsigned int color);
extern void func_0A8A30(int shadow);
extern void func_0AF180(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0AE488(unsigned int id, Rect *out, float v);
extern int func_0A8400(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_0020C62C;
extern char *func_130878(int key);
extern void func_0AA7C8(short x, short y, char *text, float sx, float sy);
extern void func_0A98D8(short x, short y, char *text, float sx, float sy);
extern void func_0AAE78(short x, short y, char *text, float sx, float sy);
extern void func_0AA510(short x, short y, char *text);
extern int func_024D98(int gadget, int player);
extern int func_024DC0(int gadget, int player);
extern int func_024430(unsigned int gadget, int step);
extern long func_0245F8(int gadget, int player);
extern GadgetRecord *func_0244F8(int gadget, int player);
extern GadgetInfo *func_024540(unsigned int gadget, int player);
extern void func_023B70(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_1306C8(char *text, unsigned int size);
extern void func_0A9640(short x, short y, char *text);
extern void func_0AD2D0(int icon, Rect *r, unsigned int color);
extern void func_0AC2C0(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0AF180(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_0244F8(gadget, player->gadget);
}

void func_0CB470(void)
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

    cell = CellId(0x403, D_00219C88, D_00219C84);
    tab = D_00219C8C + D_00219C90 * 6 + 0x425;
    gadget = D_00219D18[D_00219C88][D_00219C84];
    func_0AE3D8(cell, 0);
    func_0AE3D8(D_00219C94 + 0x414, 0);
    func_0AE828(0x3F, 0xFFFFFFFF, 0.0f);
    func_0AE3D8(cell, 1);
    func_0AE3D8(D_00219C94 + 0x414, 1);
    func_0A8A10(func_0B28A0(&D_00219CC8));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x23A, &r, 0.0f);
    if (D_0020C62C->language == 12)
        func_0AA7C8(func_0A8400(&r) + 10, r.bottom, func_130878(0x162C), 0.75f, 0.75f);
    else
        func_0AA7C8(func_0A8400(&r), r.bottom, func_130878(0x162C), 0.75f, 0.75f);
    func_0AE488(0x268, &r, 0.0f);
    func_0A98D8(r.left, r.bottom, func_130878(0x162B), 0.75f, 0.75f);
    func_0AE488(0x266, &r, 0.0f);
    func_0AAE78(r.right, r.bottom, func_130878(0x15FB), 0.75f, 0.75f);
    func_0AE488(0x265, &r, 0.0f);
    func_0AA510(func_0A8400(&r), r.bottom, func_130878(0x15F3));
    if (gadget != 0 && func_024D98(gadget, -1) && !func_024DC0(gadget, -1)) {
        GadgetRecord *record = Record(&D_0024FFC0, gadget);
        GadgetInfo *info = func_024540(gadget, -1);

        if (record != 0 && info != 0) {
            func_0AE488(0x267, &r, 0.0f);
            if (func_024430(gadget, -1)) {
                func_0A8A20(0xFFFFFF89);
                func_0A8A30(0);
            }
            func_023B70(&D_0024FFC0, text, gadget, record->level, 0x80);
            func_1306C8(text, 0x40);
            func_0A9640(r.left, r.bottom, text);
            if (func_024430(gadget, -1)) {
                func_0A8A20(0xFFFFFFFF);
                func_0A8A30(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_00219D18[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_024540(gadget, -1);
            if (info == 0 || !func_024D98(gadget, -1) || func_024DC0(gadget, -1))
                continue;
            func_0AE488(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_00219C84 && row == D_00219C88)
                color = func_0B28A0(&D_00219CF0);
            func_0AD2D0(info->icon, &r, color);
            if (func_0245F8(gadget, -1)) {
                record = Record(&D_0024FFC0, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0AC2C0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0AC2C0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_00219C8C >= 0) {
        func_0AE3D8(tab, 1);
        DrawIcon(tab, 2, func_0B28A0(&D_00219CF0), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0AE3D8(tab, 0);
    }
    DrawIcon(D_00219C94 + 0x414, 2, func_0B28A0(&D_00219CF0), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_024540(D_00219C98[i], -1);

        if (info != 0) {
            func_0AE488(i * 3 + 0x24D, &r, 0.0f);
            func_0AD2D0(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
