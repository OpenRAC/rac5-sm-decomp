/* RAC5 role
 * Symbol: func_0CCAC8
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
 * Evidence: D_0020A698 holds the gadget ids of the grid, D_0020A604 and
 *   D_0020A608 the selected column and row and D_0020A618 the quick select
 *   ids. func_023FD8 and func_023F90 return the description and the record of
 *   a gadget for the one in hand of D_0023E540, and func_023608 writes its
 *   name. What the tests func_024830, func_024858, func_023EC8 and func_024090
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CD850
 */

/* LEVEL_10.REL:0x0CD850 */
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

extern int D_0020A604;
extern int D_0020A608;
extern int D_0020A60C;
extern int D_0020A610;
extern int D_0020A614;
extern int D_0020A618[8];
extern Blend D_0020A648;
extern Blend D_0020A670;
extern int D_0020A698[3][6];
extern Player D_0023E540;

extern int func_0AF770(unsigned int id, int enable);
extern void func_0AFBC0(int id, unsigned int color, float v);
extern unsigned int func_0B3C90(const Blend *blend);
extern void func_0A9DA8(unsigned int color);
extern void func_0A9DB8(unsigned int color);
extern void func_0A9DC8(int shadow);
extern void func_0B0518(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0AF820(unsigned int id, Rect *out, float v);
extern int func_0A9798(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001FCFAC;
extern char *func_130310(int key);
extern void func_0ABB60(short x, short y, char *text, float sx, float sy);
extern void func_0AAC70(short x, short y, char *text, float sx, float sy);
extern void func_0AC210(short x, short y, char *text, float sx, float sy);
extern void func_0AB8A8(short x, short y, char *text);
extern int func_024830(int gadget, int player);
extern int func_024858(int gadget, int player);
extern int func_023EC8(unsigned int gadget, int step);
extern long func_024090(int gadget, int player);
extern GadgetRecord *func_023F90(int gadget, int player);
extern GadgetInfo *func_023FD8(unsigned int gadget, int player);
extern void func_023608(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_130160(char *text, unsigned int size);
extern void func_0AA9D8(short x, short y, char *text);
extern void func_0AE668(int icon, Rect *r, unsigned int color);
extern void func_0AD658(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B0518(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_023F90(gadget, player->gadget);
}

void func_0CCAC8(void)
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

    cell = CellId(0x403, D_0020A608, D_0020A604);
    tab = D_0020A60C + D_0020A610 * 6 + 0x425;
    gadget = D_0020A698[D_0020A608][D_0020A604];
    func_0AF770(cell, 0);
    func_0AF770(D_0020A614 + 0x414, 0);
    func_0AFBC0(0x3F, 0xFFFFFFFF, 0.0f);
    func_0AF770(cell, 1);
    func_0AF770(D_0020A614 + 0x414, 1);
    func_0A9DA8(func_0B3C90(&D_0020A648));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A9DB8(0xFFFFFFFF);
    func_0AF820(0x23A, &r, 0.0f);
    if (D_001FCFAC->language == 12)
        func_0ABB60(func_0A9798(&r) + 10, r.bottom, func_130310(0x162C), 0.75f, 0.75f);
    else
        func_0ABB60(func_0A9798(&r), r.bottom, func_130310(0x162C), 0.75f, 0.75f);
    func_0AF820(0x268, &r, 0.0f);
    func_0AAC70(r.left, r.bottom, func_130310(0x162B), 0.75f, 0.75f);
    func_0AF820(0x266, &r, 0.0f);
    func_0AC210(r.right, r.bottom, func_130310(0x15FB), 0.75f, 0.75f);
    func_0AF820(0x265, &r, 0.0f);
    func_0AB8A8(func_0A9798(&r), r.bottom, func_130310(0x15F3));
    if (gadget != 0 && func_024830(gadget, -1) && !func_024858(gadget, -1)) {
        GadgetRecord *record = Record(&D_0023E540, gadget);
        GadgetInfo *info = func_023FD8(gadget, -1);

        if (record != 0 && info != 0) {
            func_0AF820(0x267, &r, 0.0f);
            if (func_023EC8(gadget, -1)) {
                func_0A9DB8(0xFFFFFF89);
                func_0A9DC8(0);
            }
            func_023608(&D_0023E540, text, gadget, record->level, 0x80);
            func_130160(text, 0x40);
            func_0AA9D8(r.left, r.bottom, text);
            if (func_023EC8(gadget, -1)) {
                func_0A9DB8(0xFFFFFFFF);
                func_0A9DC8(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_0020A698[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_023FD8(gadget, -1);
            if (info == 0 || !func_024830(gadget, -1) || func_024858(gadget, -1))
                continue;
            func_0AF820(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_0020A604 && row == D_0020A608)
                color = func_0B3C90(&D_0020A670);
            func_0AE668(info->icon, &r, color);
            if (func_024090(gadget, -1)) {
                record = Record(&D_0023E540, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0AD658(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0AD658(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0020A60C >= 0) {
        func_0AF770(tab, 1);
        DrawIcon(tab, 2, func_0B3C90(&D_0020A670), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0AF770(tab, 0);
    }
    DrawIcon(D_0020A614 + 0x414, 2, func_0B3C90(&D_0020A670), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_023FD8(D_0020A618[i], -1);

        if (info != 0) {
            func_0AF820(i * 3 + 0x24D, &r, 0.0f);
            func_0AE668(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
