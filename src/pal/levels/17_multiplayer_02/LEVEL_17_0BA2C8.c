/* RAC5 role
 * Symbol: func_0BA2C8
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
 * Evidence: D_001A2B48 holds the gadget ids of the grid, D_001A2AB4 and
 *   D_001A2AB8 the selected column and row and D_001A2AC8 the quick select
 *   ids. func_021A90 and func_021A48 return the description and the record of
 *   a gadget for the one in hand of D_001D5390, and func_0210D8 writes its
 *   name. What the tests func_022210, func_022238, func_021928 and func_021B48
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0BAFC0
 */

/* LEVEL_17.REL:0x0BAFC0 */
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

extern int D_001A2AB4;
extern int D_001A2AB8;
extern int D_001A2ABC;
extern int D_001A2AC0;
extern int D_001A2AC4;
extern int D_001A2AC8[8];
extern Blend D_001A2AF8;
extern Blend D_001A2B20;
extern int D_001A2B48[3][6];
extern Player D_001D5390;

extern int func_09C240(unsigned int id, int enable);
extern void func_09C690(int id, unsigned int color, float v);
extern unsigned int func_0A0918(const Blend *blend);
extern void func_096848(unsigned int color);
extern void func_096858(unsigned int color);
extern void func_096868(int shadow);
extern void func_09CFE8(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_09C2F0(unsigned int id, Rect *out, float v);
extern int func_096208(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_001950B4;
extern char *func_10E8A8(int key);
extern void func_098630(short x, short y, char *text, float sx, float sy);
extern void func_097740(short x, short y, char *text, float sx, float sy);
extern void func_098CE0(short x, short y, char *text, float sx, float sy);
extern void func_098378(short x, short y, char *text);
extern int func_022210(int gadget, int player);
extern int func_022238(int gadget, int player);
extern int func_021928(unsigned int gadget, int step);
extern long func_021B48(int gadget, int player);
extern GadgetRecord *func_021A48(int gadget, int player);
extern GadgetInfo *func_021A90(unsigned int gadget, int player);
extern void func_0210D8(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_10E6F8(char *text, unsigned int size);
extern void func_0974A8(short x, short y, char *text);
extern void func_09B138(int icon, Rect *r, unsigned int color);
extern void func_09A128(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_09CFE8(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_021A48(gadget, player->gadget);
}

void func_0BA2C8(void)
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

    cell = CellId(0x403, D_001A2AB8, D_001A2AB4);
    tab = D_001A2ABC + D_001A2AC0 * 6 + 0x425;
    gadget = D_001A2B48[D_001A2AB8][D_001A2AB4];
    func_09C240(cell, 0);
    func_09C240(D_001A2AC4 + 0x414, 0);
    func_09C690(0x3F, 0xFFFFFFFF, 0.0f);
    func_09C240(cell, 1);
    func_09C240(D_001A2AC4 + 0x414, 1);
    func_096848(func_0A0918(&D_001A2AF8));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x23A, &r, 0.0f);
    if (D_001950B4->language == 12)
        func_098630(func_096208(&r) + 10, r.bottom, func_10E8A8(0x162C), 0.75f, 0.75f);
    else
        func_098630(func_096208(&r), r.bottom, func_10E8A8(0x162C), 0.75f, 0.75f);
    func_09C2F0(0x268, &r, 0.0f);
    func_097740(r.left, r.bottom, func_10E8A8(0x162B), 0.75f, 0.75f);
    func_09C2F0(0x266, &r, 0.0f);
    func_098CE0(r.right, r.bottom, func_10E8A8(0x15FB), 0.75f, 0.75f);
    func_09C2F0(0x265, &r, 0.0f);
    func_098378(func_096208(&r), r.bottom, func_10E8A8(0x15F3));
    if (gadget != 0 && func_022210(gadget, -1) && !func_022238(gadget, -1)) {
        GadgetRecord *record = Record(&D_001D5390, gadget);
        GadgetInfo *info = func_021A90(gadget, -1);

        if (record != 0 && info != 0) {
            func_09C2F0(0x267, &r, 0.0f);
            if (func_021928(gadget, -1)) {
                func_096858(0xFFFFFF89);
                func_096868(0);
            }
            func_0210D8(&D_001D5390, text, gadget, record->level, 0x80);
            func_10E6F8(text, 0x40);
            func_0974A8(r.left, r.bottom, text);
            if (func_021928(gadget, -1)) {
                func_096858(0xFFFFFFFF);
                func_096868(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_001A2B48[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_021A90(gadget, -1);
            if (info == 0 || !func_022210(gadget, -1) || func_022238(gadget, -1))
                continue;
            func_09C2F0(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_001A2AB4 && row == D_001A2AB8)
                color = func_0A0918(&D_001A2B20);
            func_09B138(info->icon, &r, color);
            if (func_021B48(gadget, -1)) {
                record = Record(&D_001D5390, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_09A128(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_09A128(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_001A2ABC >= 0) {
        func_09C240(tab, 1);
        DrawIcon(tab, 2, func_0A0918(&D_001A2B20), 1.0f, 1.0f, 0.0f, 0.0f);
        func_09C240(tab, 0);
    }
    DrawIcon(D_001A2AC4 + 0x414, 2, func_0A0918(&D_001A2B20), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_021A90(D_001A2AC8[i], -1);

        if (info != 0) {
            func_09C2F0(i * 3 + 0x24D, &r, 0.0f);
            func_09B138(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
