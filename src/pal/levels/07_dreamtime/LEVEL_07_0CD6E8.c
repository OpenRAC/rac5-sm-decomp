/* RAC5 role
 * Symbol: func_0CD6E8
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
 * Evidence: D_00215998 holds the gadget ids of the grid, D_00215904 and
 *   D_00215908 the selected column and row and D_00215918 the quick select
 *   ids. func_024C38 and func_024BF0 return the description and the record of
 *   a gadget for the one in hand of D_0024AA40, and func_024268 writes its
 *   name. What the tests func_025490, func_0254B8, func_024B28 and func_024CF0
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CE470
 */

/* LEVEL_07.REL:0x0CE470 */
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

extern int D_00215904;
extern int D_00215908;
extern int D_0021590C;
extern int D_00215910;
extern int D_00215914;
extern int D_00215918[8];
extern Blend D_00215948;
extern Blend D_00215970;
extern int D_00215998[3][6];
extern Player D_0024AA40;

extern int func_0B0658(unsigned int id, int enable);
extern void func_0B0AA8(int id, unsigned int color, float v);
extern unsigned int func_0B4B18(const Blend *blend);
extern void func_0AAC90(unsigned int color);
extern void func_0AACA0(unsigned int color);
extern void func_0AACB0(int shadow);
extern void func_0B1400(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0B0708(unsigned int id, Rect *out, float v);
extern int func_0AA680(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_002082AC;
extern char *func_1354B0(int key);
extern void func_0ACA48(short x, short y, char *text, float sx, float sy);
extern void func_0ABB58(short x, short y, char *text, float sx, float sy);
extern void func_0AD0F8(short x, short y, char *text, float sx, float sy);
extern void func_0AC790(short x, short y, char *text);
extern int func_025490(int gadget, int player);
extern int func_0254B8(int gadget, int player);
extern int func_024B28(unsigned int gadget, int step);
extern long func_024CF0(int gadget, int player);
extern GadgetRecord *func_024BF0(int gadget, int player);
extern GadgetInfo *func_024C38(unsigned int gadget, int player);
extern void func_024268(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_135300(char *text, unsigned int size);
extern void func_0AB8C0(short x, short y, char *text);
extern void func_0AF550(int icon, Rect *r, unsigned int color);
extern void func_0AE540(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B1400(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_024BF0(gadget, player->gadget);
}

void func_0CD6E8(void)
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

    cell = CellId(0x403, D_00215908, D_00215904);
    tab = D_0021590C + D_00215910 * 6 + 0x425;
    gadget = D_00215998[D_00215908][D_00215904];
    func_0B0658(cell, 0);
    func_0B0658(D_00215914 + 0x414, 0);
    func_0B0AA8(0x3F, 0xFFFFFFFF, 0.0f);
    func_0B0658(cell, 1);
    func_0B0658(D_00215914 + 0x414, 1);
    func_0AAC90(func_0B4B18(&D_00215948));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AACA0(0xFFFFFFFF);
    func_0B0708(0x23A, &r, 0.0f);
    if (D_002082AC->language == 12)
        func_0ACA48(func_0AA680(&r) + 10, r.bottom, func_1354B0(0x162C), 0.75f, 0.75f);
    else
        func_0ACA48(func_0AA680(&r), r.bottom, func_1354B0(0x162C), 0.75f, 0.75f);
    func_0B0708(0x268, &r, 0.0f);
    func_0ABB58(r.left, r.bottom, func_1354B0(0x162B), 0.75f, 0.75f);
    func_0B0708(0x266, &r, 0.0f);
    func_0AD0F8(r.right, r.bottom, func_1354B0(0x15FB), 0.75f, 0.75f);
    func_0B0708(0x265, &r, 0.0f);
    func_0AC790(func_0AA680(&r), r.bottom, func_1354B0(0x15F3));
    if (gadget != 0 && func_025490(gadget, -1) && !func_0254B8(gadget, -1)) {
        GadgetRecord *record = Record(&D_0024AA40, gadget);
        GadgetInfo *info = func_024C38(gadget, -1);

        if (record != 0 && info != 0) {
            func_0B0708(0x267, &r, 0.0f);
            if (func_024B28(gadget, -1)) {
                func_0AACA0(0xFFFFFF89);
                func_0AACB0(0);
            }
            func_024268(&D_0024AA40, text, gadget, record->level, 0x80);
            func_135300(text, 0x40);
            func_0AB8C0(r.left, r.bottom, text);
            if (func_024B28(gadget, -1)) {
                func_0AACA0(0xFFFFFFFF);
                func_0AACB0(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_00215998[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_024C38(gadget, -1);
            if (info == 0 || !func_025490(gadget, -1) || func_0254B8(gadget, -1))
                continue;
            func_0B0708(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_00215904 && row == D_00215908)
                color = func_0B4B18(&D_00215970);
            func_0AF550(info->icon, &r, color);
            if (func_024CF0(gadget, -1)) {
                record = Record(&D_0024AA40, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0AE540(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0AE540(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0021590C >= 0) {
        func_0B0658(tab, 1);
        DrawIcon(tab, 2, func_0B4B18(&D_00215970), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0B0658(tab, 0);
    }
    DrawIcon(D_00215914 + 0x414, 2, func_0B4B18(&D_00215970), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_024C38(D_00215918[i], -1);

        if (info != 0) {
            func_0B0708(i * 3 + 0x24D, &r, 0.0f);
            func_0AF550(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
