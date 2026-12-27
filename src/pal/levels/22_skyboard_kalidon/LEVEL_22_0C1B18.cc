/* RAC5 role
 * Symbol: func_0C1B18
 * Name: DrawWeaponCollection
 * Kind: descriptive
 * Subsystem: HUD / Weapon collection
 * Confidence: high
 * Behavior: Draws the weapon collection screen. It enables the 13 slot
 *   widgets, highlights the selected slot, writes the captions, and for an
 *   owned selected weapon draws its name, level, ammunition, experience bar
 *   and up to three mod swatches. When the detail view D_00163D38 is off it
 *   also draws the icon and a small experience bar for every owned slot and
 *   the highlight of the bottom row. It returns nothing.
 * Evidence: D_00163CE8 is a 3 by 5 table of weapon identifiers indexed by
 *   the cursor D_00163D28 and D_00163D24; func_01F460 and func_01F4A8 return
 *   the state and the level data of a weapon, func_01FA50 and func_01F9D8 its
 *   mods, func_09CD18 the rectangle of a widget and func_09AB50 fills a
 *   rectangle. The exact meaning of D_00163D2C and D_00163D30, the cursor of
 *   the bottom row, is read only from this use.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C2890
 */

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_0015332C;

/* LEVEL_22.REL:0x0C2890 */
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
extern Player D_00186D40;
extern TextBox D_00282820;
extern int D_00163CE8[3][5];
extern int D_00163D24;
extern int D_00163D28;
extern int D_00163D2C;
extern int D_00163D30;
extern unsigned char D_00163D38;
extern char D_00163D48[];
extern char D_00163D70[];
extern char D_00171A38[];

extern void func_01ED48(Player *player, char *text, int gadget, unsigned int level, int size);
extern int func_01F460(int gadget, int difficulty);
extern char *func_01F4A8(unsigned int gadget, int level);
extern long func_01F560(int gadget, int level);
extern void *func_01F870(unsigned int mod);
extern int func_01F9D8(int gadget, unsigned int mod, int difficulty);
extern unsigned int func_01FA50(unsigned int gadget, int slot);
extern int func_01FAD0(int gadget, unsigned int mod, int difficulty);
extern int func_01FD00(int gadget, int selector);
extern int func_01FD28(int gadget, int selector);
extern int func_096C90(Rect *rect);
extern int func_096CF0(Rect *rect);
extern void func_096E70(Rect *rect, short dx, short dy);
extern int func_096F38(Rect *rect, float scale);
extern void func_0972A0(unsigned int color);
extern void func_0972B0(unsigned int color);
extern void func_0972C0(int shadow);
extern void func_097ED0(short x, short y, char *text);
extern void func_098168(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0984B8(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y,
                        unsigned int max_width, char *text);
extern void func_098DA0(short x, short y, char *text);
extern void func_099058(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099708(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099B10(TextBox *box);
extern void func_09AB50(short left, short top, short right, short bottom, float scale_x, float scale_y,
                        float scale_z, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09BB60(int icon, Rect *rect, unsigned int color);
extern int func_09CC68(unsigned int widget, int enable);
extern int func_09CD18(unsigned int widget, Rect *rect, float value);
extern void func_09D0B8(int list, unsigned int color, float angle);
extern void func_09DA10(int widget, int align, int x, int y, float scale_x, float scale_y, float skew_x,
                        unsigned int color, float skew_y);
extern int func_0A1138(void *blend);
extern void func_0C0EA0(void);
extern void func_1097D0(char *text, unsigned int count);
extern char *func_109980(int key);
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
    func_099058(x, y, text, scale, scale);
}

static inline void DrawFitted(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y,
                                  float wide_x, float wide_y)
{
    func_0984B8(narrow_x, narrow_y, wide_x, wide_y, x, y, width, text);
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
        mod = func_01FA50(gadget, slot);                                              \
        if (func_01F9D8(gadget, mod, player->difficulty)) {                           \
            if (func_01FAD0(gadget, mod, player->difficulty)) {                       \
                tint = ((ModRecord *)func_01F870(mod))->color;                        \
            } else {                                                                  \
                tint = ((ModRecord *)func_01F870(mod))->color & 0x33FFFFFF;           \
            }                                                                         \
            func_09CD18(widget, &rect, 0.0f);                                         \
            func_09BB60(icon, &rect, PackColor(tint));                                \
        }                                                                             \
    }

extern "C" void func_0C1B18(void)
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

    selected = SlotWidget(D_00163D24, D_00163D28, 0x44D);
    cursor = SlotWidget(D_00163D2C, D_00163D30, 0x45D);
    gadget = D_00163CE8[D_00163D28][D_00163D24];
    func_09CC68(0x44A, D_00163D38);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 5; column++) {
            if (column + row * 5 >= 13) {
                func_09CC68(SlotWidget(column, row, 0x44D), 0);
            } else {
                func_09CC68(SlotWidget(column, row, 0x44D), D_00163D38 ^ 1);
            }
        }
    }
    func_09CC68(selected, 0);
    func_09CC68(0x585, 0);
    func_09D0B8(0x48, 0xFFFFFFFF, 0.0f);
    func_09CC68(selected, 1);
    func_09CC68(0x585, 1);
    if (D_00163D38 == 0) {
        func_0972A0(func_0A1138(D_00163D48));
        func_09DA10(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }
    func_09CD18(0x2EF, &rect, 0.0f);
    labelScale = 1.0f;
    switch (D_0015332C->language) {
    case 11:
        labelScale = 0.75f;
        break;
    case 2:
        labelScale = 0.9f;
        break;
    }
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x2EC, &rect, 0.0f);
    func_098DA0(func_096C90(&rect), rect.bottom, func_109980(0x15F0));
    func_09CD18(0x2EA, &rect, 0.0f);
    func_098168(rect.left, rect.bottom, func_109980(0x15F8), labelScale, labelScale);
    func_09CD18(0x2EB, &rect, 0.0f);
    func_099708(rect.right, rect.bottom, func_109980(0x15FB), labelScale, labelScale);
    if (gadget == 0 || func_01FD00(gadget, -1) == 0 || func_01FD28(gadget, -1) != 0) {
        func_0972B0(0xFF808080);
    }
    func_09CD18(0x2E9, &rect, 0.0f);
    func_098168(rect.left, rect.bottom, func_109980(0x15F7), labelScale, labelScale);
    func_09CD18(0x2E8, &rect, 0.0f);
    DrawCentered(func_096C90(&rect), rect.bottom, func_109980(0x15F9), labelScale);
    func_0972B0(0xFFFFFFFF);
    if (gadget != 0 && func_01FD00(gadget, -1) != 0 && func_01FD28(gadget, -1) == 0) {
        player = &D_00186D40;
        state = (GadgetState *)func_01F460(gadget, player->difficulty);
        info = (GadgetInfo *)func_01F4A8(gadget, -1);
        if (state != 0 && info != 0) {
            func_09CD18(0x2F0, &rect, 0.0f);
            func_01ED48(player, text, gadget, state->level, 0x100);
            func_1097D0(text, 0x40);
            if (state->level >= 4) {
                func_0972B0(0xFFFFFF89);
                func_0972C0(0);
            }
            scale = 1.0f;
            if (state->level >= 4) {
                scale = 0.68f;
            }
            func_098168(rect.left, rect.bottom, text, scale, scale);
            if (state->level >= 4) {
                func_0972B0(0xFFFFFFFF);
                func_0972C0(1);
            }
            if (info->maxAmmo != 0) {
                func_09CD18(0x2ED, &rect, 0.0f);
                sprintf(text, D_00171A38, func_109980(0x15FE), state->ammo, info->maxAmmo);
                func_097ED0(rect.left, rect.bottom, text);
            }
            func_09CD18(0x2EE, &rect, 0.0f);
            bar = rect;
            func_096E70(&bar, 2, 2);
            if (info->experienceGoal != 0) {
                bar.right = func_096F38(&bar, (float)state->experience / (float)info->experienceGoal);
                func_09AB50(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_09CD18(0x2F1, &rect, 0.0f);
                sprintf(text, D_00171A38, func_109980(0x15FF), state->experience, info->experienceGoal);
                func_1097D0(text, 0x40);
                DrawFitted(rect.left, rect.bottom, func_096CF0(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_096F38(&bar, 1.0f);
                func_09AB50(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_00163D38 != 0) {
                D_00282820.text = func_109980(info->descriptionText);
                func_099B10(&D_00282820);
            }
            DRAW_MOD(0, 0x2E5, 0x3B);
            DRAW_MOD(1, 0x2E6, 0x3C);
            DRAW_MOD(2, 0x2E7, 0x3D);
        }
    }
    if (D_00163D38 == 0) {
        for (slotRow = 0; slotRow < 3; slotRow++) {
            for (slotColumn = 0; slotColumn < 5; slotColumn++) {
                slotGadget = D_00163CE8[slotRow][slotColumn];
                if (slotGadget != 0) {
                    slotInfo = (GadgetInfo *)func_01F4A8(slotGadget, -1);
                    if (slotInfo != 0 && func_01FD00(slotGadget, -1) != 0 && func_01FD28(slotGadget, -1) == 0) {
                        func_09CD18(SlotWidget(slotColumn, slotRow, 0x2D5), &rect, 0.0f);
                        if (func_01F560(slotGadget, -1) != 0) {
                            width = ((GadgetState *)func_01F460(slotGadget, D_00186D40.difficulty))->experience * 25 / slotInfo->experienceGoal;
                            width = Clamp<short>(width, 0, 25);
                            func_09AB50(rect.left + 7, rect.top + 0x24, rect.left + 7 + width, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                        } else {
                            func_09AB50(rect.left + 7, rect.top + 0x24, rect.left + 0x20, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                        }
                        color = 0xFFFFFFFF;
                        if (slotColumn == D_00163D24 && slotRow == D_00163D28) {
                            color = func_0A1138(D_00163D48);
                        }
                        func_09BB60(slotInfo->icon, &rect, color);
                    }
                }
            }
        }
        if (D_00163D2C >= 0) {
            func_09CC68(cursor, 1);
            cursorColor = func_0A1138(D_00163D70);
            func_09DA10(cursor, 2, 0, 0, 1.0f, 1.0f, 0.0f, cursorColor, 0.0f);
            func_09CC68(cursor, 0);
        }
    }
    func_0C0EA0();
}
