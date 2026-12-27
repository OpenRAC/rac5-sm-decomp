/* RAC5 role
 * Symbol: func_0D0F20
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
 * Evidence: D_0021AB58 holds the gadget ids of the grid, D_0021AAC4 and
 *   D_0021AAC8 the selected column and row and D_0021AAD8 the quick select
 *   ids. func_0242F0 and func_0242A8 return the description and the record of
 *   a gadget for the one in hand of D_0024F950, and func_023A88 writes its
 *   name. What the tests func_024B48, func_024B70, func_0241E0 and func_0243A8
 *   mean exactly is inferred only from this use.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D1CA8
 */

/* LEVEL_04.REL:0x0D1CA8 */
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

extern int D_0021AAC4;
extern int D_0021AAC8;
extern int D_0021AACC;
extern int D_0021AAD0;
extern int D_0021AAD4;
extern int D_0021AAD8[8];
extern Blend D_0021AB08;
extern Blend D_0021AB30;
extern int D_0021AB58[3][6];
extern Player D_0024F950;

extern int func_0B38A8(unsigned int id, int enable);
extern void func_0B3CF8(int id, unsigned int color, float v);
extern unsigned int func_0B8068(const Blend *blend);
extern void func_0ADEE0(unsigned int color);
extern void func_0ADEF0(unsigned int color);
extern void func_0ADF00(int shadow);
extern void func_0B4650(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern int func_0B3958(unsigned int id, Rect *out, float v);
extern int func_0AD890(Rect *r);
extern struct DisplaySettings { char pad[0x3C]; int language; } *D_0020D12C;
extern char *func_13E930(int key);
extern void func_0AFC98(short x, short y, char *text, float sx, float sy);
extern void func_0AEDA8(short x, short y, char *text, float sx, float sy);
extern void func_0B0348(short x, short y, char *text, float sx, float sy);
extern void func_0AF9E0(short x, short y, char *text);
extern int func_024B48(int gadget, int player);
extern int func_024B70(int gadget, int player);
extern int func_0241E0(unsigned int gadget, int step);
extern long func_0243A8(int gadget, int player);
extern GadgetRecord *func_0242A8(int gadget, int player);
extern GadgetInfo *func_0242F0(unsigned int gadget, int player);
extern void func_023A88(Player *player, char *text, int gadget, unsigned int level, int size);
extern void func_13E780(char *text, unsigned int size);
extern void func_0AEB10(short x, short y, char *text);
extern void func_0B27A0(int icon, Rect *r, unsigned int color);
extern void func_0B1790(float f0, float f1, short left, short top, short right, short bottom, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f2);

static inline void DrawIcon(int id, int mode, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B4650(id, mode, 0, 0, sx, sy, z, color, angle);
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
    return func_0242A8(gadget, player->gadget);
}

void func_0D0F20(void)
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

    cell = CellId(0x403, D_0021AAC8, D_0021AAC4);
    tab = D_0021AACC + D_0021AAD0 * 6 + 0x425;
    gadget = D_0021AB58[D_0021AAC8][D_0021AAC4];
    func_0B38A8(cell, 0);
    func_0B38A8(D_0021AAD4 + 0x414, 0);
    func_0B3CF8(0x3F, 0xFFFFFFFF, 0.0f);
    func_0B38A8(cell, 1);
    func_0B38A8(D_0021AAD4 + 0x414, 1);
    func_0ADEE0(func_0B8068(&D_0021AB08));
    DrawIcon(cell, 4, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x23A, &r, 0.0f);
    if (D_0020D12C->language == 12)
        func_0AFC98(func_0AD890(&r) + 10, r.bottom, func_13E930(0x162C), 0.75f, 0.75f);
    else
        func_0AFC98(func_0AD890(&r), r.bottom, func_13E930(0x162C), 0.75f, 0.75f);
    func_0B3958(0x268, &r, 0.0f);
    func_0AEDA8(r.left, r.bottom, func_13E930(0x162B), 0.75f, 0.75f);
    func_0B3958(0x266, &r, 0.0f);
    func_0B0348(r.right, r.bottom, func_13E930(0x15FB), 0.75f, 0.75f);
    func_0B3958(0x265, &r, 0.0f);
    func_0AF9E0(func_0AD890(&r), r.bottom, func_13E930(0x15F3));
    if (gadget != 0 && func_024B48(gadget, -1) && !func_024B70(gadget, -1)) {
        GadgetRecord *record = Record(&D_0024F950, gadget);
        GadgetInfo *info = func_0242F0(gadget, -1);

        if (record != 0 && info != 0) {
            func_0B3958(0x267, &r, 0.0f);
            if (func_0241E0(gadget, -1)) {
                func_0ADEF0(0xFFFFFF89);
                func_0ADF00(0);
            }
            func_023A88(&D_0024F950, text, gadget, record->level, 0x80);
            func_13E780(text, 0x40);
            func_0AEB10(r.left, r.bottom, text);
            if (func_0241E0(gadget, -1)) {
                func_0ADEF0(0xFFFFFFFF);
                func_0ADF00(1);
            }
        }
    }
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            int gadget = D_0021AB58[row][column];
            GadgetRecord *record;
            GadgetInfo *info;

            if (gadget == 0)
                continue;
            info = func_0242F0(gadget, -1);
            if (info == 0 || !func_024B48(gadget, -1) || func_024B70(gadget, -1))
                continue;
            func_0B3958(row * 6 + column + 0x23B, &r, 0.0f);
            color = 0xFFFFFFFF;
            if (column == D_0021AAC4 && row == D_0021AAC8)
                color = func_0B8068(&D_0021AB30);
            func_0B27A0(info->icon, &r, color);
            if (func_0243A8(gadget, -1)) {
                record = Record(&D_0024F950, gadget);
                width = record->experience * 25 / info->needed;
                low.value = 0;
                high.value = 25;
                width = *Clamp(&width, &low.value, &high.value);
                func_0B1790(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + (short)(width + 7), r.top + 0x26, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 0.0f);
            } else {
                func_0B1790(1.0f, 1.0f, r.left + 7, r.top + 0x24, r.left + 0x20, r.top + 0x26, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0.0f);
            }
        }
    }
    if (D_0021AACC >= 0) {
        func_0B38A8(tab, 1);
        DrawIcon(tab, 2, func_0B8068(&D_0021AB30), 1.0f, 1.0f, 0.0f, 0.0f);
        func_0B38A8(tab, 0);
    }
    DrawIcon(D_0021AAD4 + 0x414, 2, func_0B8068(&D_0021AB30), 1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        GadgetInfo *info = func_0242F0(D_0021AAD8[i], -1);

        if (info != 0) {
            func_0B3958(i * 3 + 0x24D, &r, 0.0f);
            func_0B27A0(info->icon, &r, 0xFFFFFFFF);
        }
    }
}
