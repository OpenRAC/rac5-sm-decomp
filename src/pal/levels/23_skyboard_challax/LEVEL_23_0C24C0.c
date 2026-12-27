/* RAC5 role
 * Symbol: func_0C24C0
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
 * Evidence: D_001D4A98 holds the gadget ids of the grid, D_001D4A04 and
 *   D_001D4A08 the selected column and row and D_001D4A18 the quick select
 *   ids. func_022710 and func_0226C8 return the description and the record of
 *   a gadget for the one in hand of D_002025C0, and func_021FB0 writes its
 *   name. What the tests func_022F68, func_022F90, func_022600 and func_0227C8
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C31D8
 */

/* LEVEL_23.REL:0x0C31D8 */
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

extern int D_001D4A04;
extern int D_001D4A08;
extern int D_001D4A0C;
extern int D_001D4A10;
extern int D_001D4A14;
extern int D_001D4A18[8];
extern Blend D_001D4A48;
extern Blend D_001D4A70;
extern int D_001D4A98[3][6];
extern Player D_002025C0;

extern int func_0A53C8(unsigned int id, int enable);
extern void func_0A5818(int id, unsigned int color, float v);
extern unsigned int func_0A9898(const Blend *blend);
extern void func_09FA00(unsigned int color);
extern void func_09FA10(unsigned int color);
extern void func_09FA20(int shadow);
extern void func_0A6170(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0A5478(unsigned int id, Rect *out, float v);
extern int func_09F3F0(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001C73AC;
extern char *func_123C28(int key);
extern void func_0A17B8(short x, short y, char *text, float sx, float sy);
extern void func_0A08C8(short x, short y, char *text, float sx, float sy);
extern void func_0A1E68(short x, short y, char *text, float sx, float sy);
extern void func_0A1500(short x, short y, char *text);
extern int func_022F68(int gadget, int player);
extern int func_022F90(int gadget, int player);
extern int func_022600(unsigned int gadget, int step);
extern long func_0227C8(int gadget, int player);
extern GadgetRecord *func_0226C8(int gadget, int player);
extern GadgetInfo *func_022710(unsigned int gadget, int player);
extern void func_021FB0(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_123A78(char *text, unsigned int size);
extern void func_0A0630(short x, short y, char *text);
extern void func_0A42C0(int icon, Rect *r, unsigned int color);
extern void func_0A32B0(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0A6170(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_0226C8(gadget, player->gadget);
}

void func_0C24C0(void)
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

    cell = CellId(0x403, D_001D4A08, D_001D4A04);
    tab = D_001D4A0C + D_001D4A10 * 6 + 0x425;
    gadget = D_001D4A98[D_001D4A08][D_001D4A04];
    func_0A53C8(cell, 0);
    func_0A53C8(D_001D4A14 + 0x414, 0);
    func_0A5818(0x3F, 0xFFFFFFFF, 0.0f);
    func_0A53C8(cell, 1);
    func_0A53C8(D_001D4A14 + 0x414, 1);
    func_09FA00(func_0A9898(&D_001D4A48));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_09FA10(0xFFFFFFFF);
    func_0A5478(0x23A, &r, 0.0f);
    if (D_001C73AC->language == 12)
        func_0A17B8(func_09F3F0(&r) + 10, r.bottom, func_123C28(0x162C), 0.75f, 0.75f);
    else
        func_0A17B8(func_09F3F0(&r), r.bottom, func_123C28(0x162C), 0.75f, 0.75f);
    func_0A5478(0x268, &r, 0.0f);
    func_0A08C8(r.left, r.bottom, func_123C28(0x162B), 0.75f, 0.75f);
    func_0A5478(0x266, &r, 0.0f);
    func_0A1E68(r.right, r.bottom, func_123C28(0x15FB), 0.75f, 0.75f);
    func_0A5478(0x265, &r, 0.0f);
    func_0A1500(func_09F3F0(&r), r.bottom, func_123C28(0x15F3));
    if (gadget != 0 && func_022F68(gadget, -1) && !func_022F90(gadget, -1)) {
        GadgetRecord *record = Record(&D_002025C0, gadget);
        GadgetInfo *info = func_022710(gadget, -1);

        if (record != 0 && info != 0) {
            func_0A5478(0x267, &r, 0.0f);
            if (func_022600(gadget, -1)) {
                func_09FA10(0xFFFFFF89);
                func_09FA20(0);
            }
            func_021FB0(&D_002025C0, text, gadget, record->level, 0x80);
            func_123A78(text, 0x40);
            func_0A0630(r.left, r.bottom, text);
            if (func_022600(gadget, -1)) {
                func_09FA10(0xFFFFFFFF);
                func_09FA20(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_001D4A98[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_022710(gadget, -1);
            if (info == 0 || !func_022F68(gadget, -1) || func_022F90(gadget, -1))
                continue;
            func_0A5478(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_001D4A04 && row == D_001D4A08)
                color = func_0A9898(&D_001D4A70);
            func_0A42C0(info->icon, &r, color);
            if (func_0227C8(gadget, -1)) {
                record = Record(&D_002025C0, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0A32B0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0A32B0(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_001D4A0C >= 0) {
        func_0A53C8(tab, 1);
        DrawIcon(tab, 2, func_0A9898(&D_001D4A70), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0A53C8(tab, 0);
    }
    DrawIcon(D_001D4A14 + 0x414, 2, func_0A9898(&D_001D4A70), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_022710(D_001D4A18[i], -1);

        if (info != 0) {
            func_0A5478(i * 3 + 0x24D, &r, 0.0f);
            func_0A42C0(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
