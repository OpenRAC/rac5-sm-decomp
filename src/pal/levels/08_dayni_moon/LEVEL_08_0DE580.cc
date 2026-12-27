/* RAC5 role
 * Symbol: func_0DE580
 * Name: DrawWeaponCollection
 * Kind: descriptive
 * Subsystem: HUD / Weapon collection
 * Confidence: high
 * Behavior: Draws the weapon collection screen. It enables the 13 slot
 *   widgets, highlights the selected slot, writes the captions, and for an
 *   owned selected weapon draws its name, level, ammunition, experience bar
 *   and up to three mod swatches. When the detail view D_0024D878 is off it
 *   also draws the icon and a small experience bar for every owned slot and
 *   the highlight of the bottom row. It returns nothing.
 * Evidence: D_0024D828 is a 3 by 5 table of weapon identifiers indexed by
 *   the cursor D_0024D868 and D_0024D864; func_024EA8 and func_024EF0 return
 *   the state and the level data of a weapon, func_025498 and func_025420 its
 *   mods, func_0B9040 the rectangle of a widget and func_0B6E78 fills a
 *   rectangle. The exact meaning of D_0024D86C and D_0024D870, the cursor of
 *   the bottom row, is read only from this use.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0DF368
 */

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_0023CB2C;

/* LEVEL_08.REL:0x0DF368 */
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
extern Player D_002843D0;
extern TextBox D_0037BEE0;
extern int D_0024D828[3][5];
extern int D_0024D864;
extern int D_0024D868;
extern int D_0024D86C;
extern int D_0024D870;
extern unsigned char D_0024D878;
extern char D_0024D888[];
extern char D_0024D8B0[];
extern char D_0025E238[];

extern void func_024520(Player *player, char *text, int gadget, unsigned int level, int size);
extern int func_024EA8(int gadget, int difficulty);
extern char *func_024EF0(unsigned int gadget, int level);
extern long func_024FA8(int gadget, int level);
extern void *func_0252B8(unsigned int mod);
extern int func_025420(int gadget, unsigned int mod, int difficulty);
extern unsigned int func_025498(unsigned int gadget, int slot);
extern int func_025518(int gadget, unsigned int mod, int difficulty);
extern int func_025748(int gadget, int selector);
extern int func_025770(int gadget, int selector);
extern int func_0B2F78(Rect *rect);
extern int func_0B2FD8(Rect *rect);
extern void func_0B3158(Rect *rect, short dx, short dy);
extern int func_0B3260(Rect *rect, float scale);
extern void func_0B35C8(unsigned int color);
extern void func_0B35D8(unsigned int color);
extern void func_0B35E8(int shadow);
extern void func_0B41F8(short x, short y, char *text);
extern void func_0B4490(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B47E0(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y,
                        unsigned int max_width, char *text);
extern void func_0B50C8(short x, short y, char *text);
extern void func_0B5380(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B5A30(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B5E38(TextBox *box);
extern void func_0B6E78(short left, short top, short right, short bottom, float scale_x, float scale_y,
                        float scale_z, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_0B7E88(int icon, Rect *rect, unsigned int color);
extern int func_0B8F90(unsigned int widget, int enable);
extern int func_0B9040(unsigned int widget, Rect *rect, float value);
extern void func_0B93E0(int list, unsigned int color, float angle);
extern void func_0B9D38(int widget, int align, int x, int y, float scale_x, float scale_y, float skew_x,
                        unsigned int color, float skew_y);
extern int func_0BD750(void *blend);
extern void func_0DD908(void);
extern void func_143838(char *text, unsigned int count);
extern char *func_1439E8(int key);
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
    func_0B5380(x, y, text, scale, scale);
}

static inline void DrawFitted(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y,
                                  float wide_x, float wide_y)
{
    func_0B47E0(narrow_x, narrow_y, wide_x, wide_y, x, y, width, text);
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
        mod = func_025498(gadget, slot);                                              \
        if (func_025420(gadget, mod, player->difficulty)) {                           \
            if (func_025518(gadget, mod, player->difficulty)) {                       \
                tint = ((ModRecord *)func_0252B8(mod))->color;                        \
            } else {                                                                  \
                tint = ((ModRecord *)func_0252B8(mod))->color & 0x33FFFFFF;           \
            }                                                                         \
            func_0B9040(widget, &rect, 0.0f);                                         \
            func_0B7E88(icon, &rect, PackColor(tint));                                \
        }                                                                             \
    }

extern "C" void func_0DE580(void)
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

    selected = SlotWidget(D_0024D864, D_0024D868, 0x44D);
    cursor = SlotWidget(D_0024D86C, D_0024D870, 0x45D);
    gadget = D_0024D828[D_0024D868][D_0024D864];
    func_0B8F90(0x44A, D_0024D878);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 5; column++) {
            if (column + row * 5 >= 13) {
                func_0B8F90(SlotWidget(column, row, 0x44D), 0);
            } else {
                func_0B8F90(SlotWidget(column, row, 0x44D), D_0024D878 ^ 1);
            }
        }
    }
    func_0B8F90(selected, 0);
    func_0B8F90(0x585, 0);
    func_0B93E0(0x48, 0xFFFFFFFF, 0.0f);
    func_0B8F90(selected, 1);
    func_0B8F90(0x585, 1);
    if (D_0024D878 == 0) {
        func_0B35C8(func_0BD750(D_0024D888));
        func_0B9D38(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }
    func_0B9040(0x2EF, &rect, 0.0f);
    labelScale = 1.0f;
    switch (D_0023CB2C->language) {
    case 11:
        labelScale = 0.75f;
        break;
    case 2:
        labelScale = 0.9f;
        break;
    }
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x2EC, &rect, 0.0f);
    func_0B50C8(func_0B2F78(&rect), rect.bottom, func_1439E8(0x15F0));
    func_0B9040(0x2EA, &rect, 0.0f);
    func_0B4490(rect.left, rect.bottom, func_1439E8(0x15F8), labelScale, labelScale);
    func_0B9040(0x2EB, &rect, 0.0f);
    func_0B5A30(rect.right, rect.bottom, func_1439E8(0x15FB), labelScale, labelScale);
    if (gadget == 0 || func_025748(gadget, -1) == 0 || func_025770(gadget, -1) != 0) {
        func_0B35D8(0xFF808080);
    }
    func_0B9040(0x2E9, &rect, 0.0f);
    func_0B4490(rect.left, rect.bottom, func_1439E8(0x15F7), labelScale, labelScale);
    func_0B9040(0x2E8, &rect, 0.0f);
    DrawCentered(func_0B2F78(&rect), rect.bottom, func_1439E8(0x15F9), labelScale);
    func_0B35D8(0xFFFFFFFF);
    if (gadget != 0 && func_025748(gadget, -1) != 0 && func_025770(gadget, -1) == 0) {
        player = &D_002843D0;
        state = (GadgetState *)func_024EA8(gadget, player->difficulty);
        info = (GadgetInfo *)func_024EF0(gadget, -1);
        if (state != 0 && info != 0) {
            func_0B9040(0x2F0, &rect, 0.0f);
            func_024520(player, text, gadget, state->level, 0x100);
            func_143838(text, 0x40);
            if (state->level >= 4) {
                func_0B35D8(0xFFFFFF89);
                func_0B35E8(0);
            }
            scale = 1.0f;
            if (state->level >= 4) {
                scale = 0.68f;
            }
            func_0B4490(rect.left, rect.bottom, text, scale, scale);
            if (state->level >= 4) {
                func_0B35D8(0xFFFFFFFF);
                func_0B35E8(1);
            }
            if (info->maxAmmo != 0) {
                func_0B9040(0x2ED, &rect, 0.0f);
                sprintf(text, D_0025E238, func_1439E8(0x15FE), state->ammo, info->maxAmmo);
                func_0B41F8(rect.left, rect.bottom, text);
            }
            func_0B9040(0x2EE, &rect, 0.0f);
            bar = rect;
            func_0B3158(&bar, 2, 2);
            if (info->experienceGoal != 0) {
                bar.right = func_0B3260(&bar, (float)state->experience / (float)info->experienceGoal);
                func_0B6E78(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_0B9040(0x2F1, &rect, 0.0f);
                sprintf(text, D_0025E238, func_1439E8(0x15FF), state->experience, info->experienceGoal);
                func_143838(text, 0x40);
                DrawFitted(rect.left, rect.bottom, func_0B2FD8(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_0B3260(&bar, 1.0f);
                func_0B6E78(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_0024D878 != 0) {
                D_0037BEE0.text = func_1439E8(info->descriptionText);
                func_0B5E38(&D_0037BEE0);
            }
            DRAW_MOD(0, 0x2E5, 0x3B);
            DRAW_MOD(1, 0x2E6, 0x3C);
            DRAW_MOD(2, 0x2E7, 0x3D);
        }
    }
    if (D_0024D878 == 0) {
        for (slotRow = 0; slotRow < 3; slotRow++) {
            for (slotColumn = 0; slotColumn < 5; slotColumn++) {
                slotGadget = D_0024D828[slotRow][slotColumn];
                if (slotGadget != 0) {
                    slotInfo = (GadgetInfo *)func_024EF0(slotGadget, -1);
                    if (slotInfo != 0 && func_025748(slotGadget, -1) != 0 && func_025770(slotGadget, -1) == 0) {
                        func_0B9040(SlotWidget(slotColumn, slotRow, 0x2D5), &rect, 0.0f);
                        if (func_024FA8(slotGadget, -1) != 0) {
                            width = ((GadgetState *)func_024EA8(slotGadget, D_002843D0.difficulty))->experience * 25 / slotInfo->experienceGoal;
                            width = Clamp<short>(width, 0, 25);
                            func_0B6E78(rect.left + 7, rect.top + 0x24, rect.left + 7 + width, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                        } else {
                            func_0B6E78(rect.left + 7, rect.top + 0x24, rect.left + 0x20, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                        }
                        color = 0xFFFFFFFF;
                        if (slotColumn == D_0024D864 && slotRow == D_0024D868) {
                            color = func_0BD750(D_0024D888);
                        }
                        func_0B7E88(slotInfo->icon, &rect, color);
                    }
                }
            }
        }
        if (D_0024D86C >= 0) {
            func_0B8F90(cursor, 1);
            cursorColor = func_0BD750(D_0024D8B0);
            func_0B9D38(cursor, 2, 0, 0, 1.0f, 1.0f, 0.0f, cursorColor, 0.0f);
            func_0B8F90(cursor, 0);
        }
    }
    func_0DD908();
}
