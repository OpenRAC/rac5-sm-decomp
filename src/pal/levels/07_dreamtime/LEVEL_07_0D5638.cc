/* RAC5 role
 * Symbol: func_0D5638
 * Name: DrawWeaponCollection
 * Kind: descriptive
 * Subsystem: HUD / Weapon collection
 * Confidence: high
 * Behavior: Draws the weapon collection screen. It enables the 13 slot
 *   widgets, highlights the selected slot, writes the captions, and for an
 *   owned selected weapon draws its name, level, ammunition, experience bar
 *   and up to three mod swatches. When the detail view D_00218CB8 is off it
 *   also draws the icon and a small experience bar for every owned slot and
 *   the highlight of the bottom row. It returns nothing.
 * Evidence: D_00218C68 is a 3 by 5 table of weapon identifiers indexed by
 *   the cursor D_00218CA8 and D_00218CA4; func_024BF0 and func_024C38 return
 *   the state and the level data of a weapon, func_0251E0 and func_025168 its
 *   mods, func_0B0708 the rectangle of a widget and func_0AE540 fills a
 *   rectangle. The exact meaning of D_00218CAC and D_00218CB0, the cursor of
 *   the bottom row, is read only from this use.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D6420
 */

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_002082AC;

/* LEVEL_07.REL:0x0D6420 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad00[0x14];
    int descriptionText;
    int icon;
    char pad1C[0x4];
    unsigned int experienceGoal;
    char pad24[0x14];
    int maxAmmo;
} GadgetInfo;

typedef struct {
    char pad00[0x3C];
    unsigned int level;
    int ammo;
    unsigned int experience;
} GadgetState;

typedef struct {
    char pad00[0x14];
    unsigned int color;
} ModRecord;

typedef struct {
    char pad00[0xF8];
    int difficulty;
} Player;

typedef struct {
    char pad00[0x14];
    char *text;
} TextBox;

extern "C" {
extern Player D_0024AA40;
extern TextBox D_00342560;
extern int D_00218C68[3][5];
extern int D_00218CA4;
extern int D_00218CA8;
extern int D_00218CAC;
extern int D_00218CB0;
extern unsigned char D_00218CB8;
extern char D_00218CC8[];
extern char D_00218CF0[];
extern char D_002292B8[];

extern void func_024268(Player *player, char *text, int gadget, unsigned int level, int size);
extern int func_024BF0(int gadget, int difficulty);
extern char *func_024C38(unsigned int gadget, int level);
extern long func_024CF0(int gadget, int level);
extern void *func_025000(unsigned int mod);
extern int func_025168(int gadget, unsigned int mod, int difficulty);
extern unsigned int func_0251E0(unsigned int gadget, int slot);
extern int func_025260(int gadget, unsigned int mod, int difficulty);
extern int func_025490(int gadget, int selector);
extern int func_0254B8(int gadget, int selector);
extern int func_0AA680(Rect *rect);
extern int func_0AA6E0(Rect *rect);
extern void func_0AA860(Rect *rect, short dx, short dy);
extern int func_0AA928(Rect *rect, float scale);
extern void func_0AAC90(unsigned int color);
extern void func_0AACA0(unsigned int color);
extern void func_0AACB0(int shadow);
extern void func_0AB8C0(short x, short y, char *text);
extern void func_0ABB58(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0ABEA8(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y,
                        unsigned int max_width, char *text);
extern void func_0AC790(short x, short y, char *text);
extern void func_0ACA48(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AD0F8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AD500(TextBox *box);
extern void func_0AE540(short left, short top, short right, short bottom, float scale_x, float scale_y,
                        float scale_z, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_0AF550(int icon, Rect *rect, unsigned int color);
extern int func_0B0658(unsigned int widget, int enable);
extern int func_0B0708(unsigned int widget, Rect *rect, float value);
extern void func_0B0AA8(int list, unsigned int color, float angle);
extern void func_0B1400(int widget, int align, int x, int y, float scale_x, float scale_y, float skew_x,
                        unsigned int color, float skew_y);
extern int func_0B4B18(void *blend);
extern void func_0D49C0(void);
extern void func_135300(char *text, unsigned int count);
extern char *func_1354B0(int key);
extern int sprintf(char *buffer, char *format, ...);
}

static inline int SlotWidget(int column, int row, int base)
{
    return column + (row * 5 + base);
}

template <class T> inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}


static inline void DrawCentered(short x, short y, char *text, float scale)
{
    func_0ACA48(x, y, text, scale, scale);
}

static inline void DrawFitted(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y,
                                  float wide_x, float wide_y)
{
    func_0ABEA8(narrow_x, narrow_y, wide_x, wide_y, x, y, width, text);
}

static inline unsigned int PackColor(unsigned int color)
{
    unsigned int packed;

    packed = (color >> 24) << 24;
    packed |= color & 0xFF0000;
    packed |= color & 0xFF00;
    packed |= color & 0xFF;
    return packed;
}

#define DRAW_MOD(slot, widget, icon)                                                  \
    {                                                                                 \
        unsigned int mod;                                                             \
        unsigned int tint;                                                            \
                                                                                      \
        mod = func_0251E0(gadget, slot);                                              \
        if (func_025168(gadget, mod, player->difficulty)) {                           \
            if (func_025260(gadget, mod, player->difficulty)) {                       \
                tint = ((ModRecord *)func_025000(mod))->color;                        \
            } else {                                                                  \
                tint = ((ModRecord *)func_025000(mod))->color & 0x33FFFFFF;           \
            }                                                                         \
            func_0B0708(widget, &rect, 0.0f);                                         \
            func_0AF550(icon, &rect, PackColor(tint));                                \
        }                                                                             \
    }

extern "C" void func_0D5638(void)
{
    Rect rect;
    char text[256];
    Rect bar;
    short width;
    int cursor;
    int selected;
    int gadget;
    unsigned int row;
    unsigned int column;
    unsigned int slotRow;
    unsigned int slotColumn;
    int slotGadget;
    GadgetInfo *slotInfo;
    Player *player;
    GadgetState *state;
    GadgetInfo *info;
    unsigned int color;
    unsigned int cursorColor;
    float labelScale;
    float scale;

    selected = SlotWidget(D_00218CA4, D_00218CA8, 0x44D);
    cursor = SlotWidget(D_00218CAC, D_00218CB0, 0x45D);
    gadget = D_00218C68[D_00218CA8][D_00218CA4];
    func_0B0658(0x44A, D_00218CB8);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 5; column++) {
            if (column + row * 5 >= 13) {
                func_0B0658(SlotWidget(column, row, 0x44D), 0);
            } else {
                func_0B0658(SlotWidget(column, row, 0x44D), D_00218CB8 ^ 1);
            }
        }
    }
    func_0B0658(selected, 0);
    func_0B0658(0x585, 0);
    func_0B0AA8(0x48, 0xFFFFFFFF, 0.0f);
    func_0B0658(selected, 1);
    func_0B0658(0x585, 1);
    if (D_00218CB8 == 0) {
        func_0AAC90(func_0B4B18(D_00218CC8));
        func_0B1400(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }
    func_0B0708(0x2EF, &rect, 0.0f);
    labelScale = 1.0f;
    switch (D_002082AC->language) {
    case 11:
        labelScale = 0.75f;
        break;
    case 2:
        labelScale = 0.9f;
        break;
    }
    func_0AACA0(0xFFFFFFFF);
    func_0B0708(0x2EC, &rect, 0.0f);
    func_0AC790(func_0AA680(&rect), rect.bottom, func_1354B0(0x15F0));
    func_0B0708(0x2EA, &rect, 0.0f);
    func_0ABB58(rect.left, rect.bottom, func_1354B0(0x15F8), labelScale, labelScale);
    func_0B0708(0x2EB, &rect, 0.0f);
    func_0AD0F8(rect.right, rect.bottom, func_1354B0(0x15FB), labelScale, labelScale);
    if (gadget == 0 || func_025490(gadget, -1) == 0 || func_0254B8(gadget, -1) != 0) {
        func_0AACA0(0xFF808080);
    }
    func_0B0708(0x2E9, &rect, 0.0f);
    func_0ABB58(rect.left, rect.bottom, func_1354B0(0x15F7), labelScale, labelScale);
    func_0B0708(0x2E8, &rect, 0.0f);
    DrawCentered(func_0AA680(&rect), rect.bottom, func_1354B0(0x15F9), labelScale);
    func_0AACA0(0xFFFFFFFF);
    if (gadget != 0 && func_025490(gadget, -1) != 0 && func_0254B8(gadget, -1) == 0) {
        player = &D_0024AA40;
        state = (GadgetState *)func_024BF0(gadget, player->difficulty);
        info = (GadgetInfo *)func_024C38(gadget, -1);
        if (state != 0 && info != 0) {
            func_0B0708(0x2F0, &rect, 0.0f);
            func_024268(player, text, gadget, state->level, 0x100);
            func_135300(text, 0x40);
            if (state->level >= 4) {
                func_0AACA0(0xFFFFFF89);
                func_0AACB0(0);
            }
            scale = 1.0f;
            if (state->level >= 4) {
                scale = 0.68f;
            }
            func_0ABB58(rect.left, rect.bottom, text, scale, scale);
            if (state->level >= 4) {
                func_0AACA0(0xFFFFFFFF);
                func_0AACB0(1);
            }
            if (info->maxAmmo != 0) {
                func_0B0708(0x2ED, &rect, 0.0f);
                sprintf(text, D_002292B8, func_1354B0(0x15FE), state->ammo, info->maxAmmo);
                func_0AB8C0(rect.left, rect.bottom, text);
            }
            func_0B0708(0x2EE, &rect, 0.0f);
            bar = rect;
            func_0AA860(&bar, 2, 2);
            if (info->experienceGoal != 0) {
                bar.right = func_0AA928(&bar, (float)state->experience / (float)info->experienceGoal);
                func_0AE540(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_0B0708(0x2F1, &rect, 0.0f);
                sprintf(text, D_002292B8, func_1354B0(0x15FF), state->experience, info->experienceGoal);
                func_135300(text, 0x40);
                DrawFitted(rect.left, rect.bottom, func_0AA6E0(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_0AA928(&bar, 1.0f);
                func_0AE540(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_00218CB8 != 0) {
                D_00342560.text = func_1354B0(info->descriptionText);
                func_0AD500(&D_00342560);
            }
            DRAW_MOD(0, 0x2E5, 0x3B);
            DRAW_MOD(1, 0x2E6, 0x3C);
            DRAW_MOD(2, 0x2E7, 0x3D);
        }
    }
    if (D_00218CB8 == 0) {
        for (slotRow = 0; slotRow < 3; slotRow++) {
            for (slotColumn = 0; slotColumn < 5; slotColumn++) {
                slotGadget = D_00218C68[slotRow][slotColumn];
                if (slotGadget != 0) {
                    slotInfo = (GadgetInfo *)func_024C38(slotGadget, -1);
                    if (slotInfo != 0 && func_025490(slotGadget, -1) != 0 && func_0254B8(slotGadget, -1) == 0) {
                        func_0B0708(SlotWidget(slotColumn, slotRow, 0x2D5), &rect, 0.0f);
                        if (func_024CF0(slotGadget, -1) != 0) {
                            width = ((GadgetState *)func_024BF0(slotGadget, D_0024AA40.difficulty))->experience * 25 / slotInfo->experienceGoal;
                            width = Clamp<short>(width, 0, 25);
                            func_0AE540(rect.left + 7, rect.top + 0x24, rect.left + 7 + width, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                        } else {
                            func_0AE540(rect.left + 7, rect.top + 0x24, rect.left + 0x20, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                        }
                        color = 0xFFFFFFFF;
                        if (slotColumn == D_00218CA4 && slotRow == D_00218CA8) {
                            color = func_0B4B18(D_00218CC8);
                        }
                        func_0AF550(slotInfo->icon, &rect, color);
                    }
                }
            }
        }
        if (D_00218CAC >= 0) {
            func_0B0658(cursor, 1);
            cursorColor = func_0B4B18(D_00218CF0);
            func_0B1400(cursor, 2, 0, 0, 1.0f, 1.0f, 0.0f, cursorColor, 0.0f);
            func_0B0658(cursor, 0);
        }
    }
    func_0D49C0();
}
