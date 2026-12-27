/* RAC5 role
 * Symbol: func_0B3C18
 * Name: DrawWeaponCollection
 * Kind: descriptive
 * Subsystem: HUD / Weapon collection
 * Confidence: high
 * Behavior: Draws the weapon collection screen. It enables the 13 slot
 *   widgets, highlights the selected slot, writes the captions, and for an
 *   owned selected weapon draws its name, level, ammunition, experience bar
 *   and up to three mod swatches. When the detail view D_00159638 is off it
 *   also draws the icon and a small experience bar for every owned slot and
 *   the highlight of the bottom row. It returns nothing.
 * Evidence: D_001595E8 is a 3 by 5 table of weapon identifiers indexed by
 *   the cursor D_00159628 and D_00159624; func_01E990 and func_01E9D8 return
 *   the state and the level data of a weapon, func_01EF80 and func_01EF08 its
 *   mods, func_08EFD0 the rectangle of a widget and func_08CE08 fills a
 *   rectangle. The exact meaning of D_0015962C and D_00159630, the cursor of
 *   the bottom row, is read only from this use.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0B4950, LEVEL_21.REL + 0x0B4950
 */

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_00148C2C;

/* LEVEL_15.REL:0x0B4950 */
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
extern Player D_0017D2C0;
extern TextBox D_002444A0;
extern int D_001595E8[3][5];
extern int D_00159624;
extern int D_00159628;
extern int D_0015962C;
extern int D_00159630;
extern unsigned char D_00159638;
extern char D_00159648[];
extern char D_00159670[];
extern char D_00168D38[];

extern void func_01E290(Player *player, char *text, int gadget, unsigned int level, int size);
extern int func_01E990(int gadget, int difficulty);
extern char *func_01E9D8(unsigned int gadget, int level);
extern long func_01EA90(int gadget, int level);
extern void *func_01EDA0(unsigned int mod);
extern int func_01EF08(int gadget, unsigned int mod, int difficulty);
extern unsigned int func_01EF80(unsigned int gadget, int slot);
extern int func_01F000(int gadget, unsigned int mod, int difficulty);
extern int func_01F230(int gadget, int selector);
extern int func_01F258(int gadget, int selector);
extern int func_088F48(Rect *rect);
extern int func_088FA8(Rect *rect);
extern void func_089128(Rect *rect, short dx, short dy);
extern int func_0891F0(Rect *rect, float scale);
extern void func_089558(unsigned int color);
extern void func_089568(unsigned int color);
extern void func_089578(int shadow);
extern void func_08A188(short x, short y, char *text);
extern void func_08A420(short x, short y, char *text, float scale_x, float scale_y);
extern void func_08A770(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y,
                        unsigned int max_width, char *text);
extern void func_08B058(short x, short y, char *text);
extern void func_08B310(short x, short y, char *text, float scale_x, float scale_y);
extern void func_08B9C0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_08BDC8(TextBox *box);
extern void func_08CE08(short left, short top, short right, short bottom, float scale_x, float scale_y,
                        float scale_z, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_08DE18(int icon, Rect *rect, unsigned int color);
extern int func_08EF20(unsigned int widget, int enable);
extern int func_08EFD0(unsigned int widget, Rect *rect, float value);
extern void func_08F370(int list, unsigned int color, float angle);
extern void func_08FCC8(int widget, int align, int x, int y, float scale_x, float scale_y, float skew_x,
                        unsigned int color, float skew_y);
extern int func_093380(void *blend);
extern void func_0B2FA0(void);
extern void func_0F11C8(char *text, unsigned int count);
extern char *func_0F1378(int key);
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
    func_08B310(x, y, text, scale, scale);
}

static inline void DrawFitted(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y,
                                  float wide_x, float wide_y)
{
    func_08A770(narrow_x, narrow_y, wide_x, wide_y, x, y, width, text);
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
        mod = func_01EF80(gadget, slot);                                              \
        if (func_01EF08(gadget, mod, player->difficulty)) {                           \
            if (func_01F000(gadget, mod, player->difficulty)) {                       \
                tint = ((ModRecord *)func_01EDA0(mod))->color;                        \
            } else {                                                                  \
                tint = ((ModRecord *)func_01EDA0(mod))->color & 0x33FFFFFF;           \
            }                                                                         \
            func_08EFD0(widget, &rect, 0.0f);                                         \
            func_08DE18(icon, &rect, PackColor(tint));                                \
        }                                                                             \
    }

extern "C" void func_0B3C18(void)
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

    selected = SlotWidget(D_00159624, D_00159628, 0x44D);
    cursor = SlotWidget(D_0015962C, D_00159630, 0x45D);
    gadget = D_001595E8[D_00159628][D_00159624];
    func_08EF20(0x44A, D_00159638);
    for (row = 0; row < 3; row++) {
        for (column = 0; column < 5; column++) {
            if (column + row * 5 >= 13) {
                func_08EF20(SlotWidget(column, row, 0x44D), 0);
            } else {
                func_08EF20(SlotWidget(column, row, 0x44D), D_00159638 ^ 1);
            }
        }
    }
    func_08EF20(selected, 0);
    func_08EF20(0x585, 0);
    func_08F370(0x48, 0xFFFFFFFF, 0.0f);
    func_08EF20(selected, 1);
    func_08EF20(0x585, 1);
    if (D_00159638 == 0) {
        func_089558(func_093380(D_00159648));
        func_08FCC8(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }
    func_08EFD0(0x2EF, &rect, 0.0f);
    labelScale = 1.0f;
    switch (D_00148C2C->language) {
    case 11:
        labelScale = 0.75f;
        break;
    case 2:
        labelScale = 0.9f;
        break;
    }
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x2EC, &rect, 0.0f);
    func_08B058(func_088F48(&rect), rect.bottom, func_0F1378(0x15F0));
    func_08EFD0(0x2EA, &rect, 0.0f);
    func_08A420(rect.left, rect.bottom, func_0F1378(0x15F8), labelScale, labelScale);
    func_08EFD0(0x2EB, &rect, 0.0f);
    func_08B9C0(rect.right, rect.bottom, func_0F1378(0x15FB), labelScale, labelScale);
    if (gadget == 0 || func_01F230(gadget, -1) == 0 || func_01F258(gadget, -1) != 0) {
        func_089568(0xFF808080);
    }
    func_08EFD0(0x2E9, &rect, 0.0f);
    func_08A420(rect.left, rect.bottom, func_0F1378(0x15F7), labelScale, labelScale);
    func_08EFD0(0x2E8, &rect, 0.0f);
    DrawCentered(func_088F48(&rect), rect.bottom, func_0F1378(0x15F9), labelScale);
    func_089568(0xFFFFFFFF);
    if (gadget != 0 && func_01F230(gadget, -1) != 0 && func_01F258(gadget, -1) == 0) {
        player = &D_0017D2C0;
        state = (GadgetState *)func_01E990(gadget, player->difficulty);
        info = (GadgetInfo *)func_01E9D8(gadget, -1);
        if (state != 0 && info != 0) {
            func_08EFD0(0x2F0, &rect, 0.0f);
            func_01E290(player, text, gadget, state->level, 0x100);
            func_0F11C8(text, 0x40);
            if (state->level >= 4) {
                func_089568(0xFFFFFF89);
                func_089578(0);
            }
            scale = 1.0f;
            if (state->level >= 4) {
                scale = 0.68f;
            }
            func_08A420(rect.left, rect.bottom, text, scale, scale);
            if (state->level >= 4) {
                func_089568(0xFFFFFFFF);
                func_089578(1);
            }
            if (info->maxAmmo != 0) {
                func_08EFD0(0x2ED, &rect, 0.0f);
                sprintf(text, D_00168D38, func_0F1378(0x15FE), state->ammo, info->maxAmmo);
                func_08A188(rect.left, rect.bottom, text);
            }
            func_08EFD0(0x2EE, &rect, 0.0f);
            bar = rect;
            func_089128(&bar, 2, 2);
            if (info->experienceGoal != 0) {
                bar.right = func_0891F0(&bar, (float)state->experience / (float)info->experienceGoal);
                func_08CE08(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_08EFD0(0x2F1, &rect, 0.0f);
                sprintf(text, D_00168D38, func_0F1378(0x15FF), state->experience, info->experienceGoal);
                func_0F11C8(text, 0x40);
                DrawFitted(rect.left, rect.bottom, func_088FA8(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_0891F0(&bar, 1.0f);
                func_08CE08(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f,
                            0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_00159638 != 0) {
                D_002444A0.text = func_0F1378(info->descriptionText);
                func_08BDC8(&D_002444A0);
            }
            DRAW_MOD(0, 0x2E5, 0x3B);
            DRAW_MOD(1, 0x2E6, 0x3C);
            DRAW_MOD(2, 0x2E7, 0x3D);
        }
    }
    if (D_00159638 == 0) {
        for (slotRow = 0; slotRow < 3; slotRow++) {
            for (slotColumn = 0; slotColumn < 5; slotColumn++) {
                slotGadget = D_001595E8[slotRow][slotColumn];
                if (slotGadget != 0) {
                    slotInfo = (GadgetInfo *)func_01E9D8(slotGadget, -1);
                    if (slotInfo != 0 && func_01F230(slotGadget, -1) != 0 && func_01F258(slotGadget, -1) == 0) {
                        func_08EFD0(SlotWidget(slotColumn, slotRow, 0x2D5), &rect, 0.0f);
                        if (func_01EA90(slotGadget, -1) != 0) {
                            width = ((GadgetState *)func_01E990(slotGadget, D_0017D2C0.difficulty))->experience * 25 / slotInfo->experienceGoal;
                            width = Clamp<short>(width, 0, 25);
                            func_08CE08(rect.left + 7, rect.top + 0x24, rect.left + 7 + width, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                        } else {
                            func_08CE08(rect.left + 7, rect.top + 0x24, rect.left + 0x20, rect.top + 0x26, 1.0f, 1.0f, 0.0f,
                                        0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                        }
                        color = 0xFFFFFFFF;
                        if (slotColumn == D_00159624 && slotRow == D_00159628) {
                            color = func_093380(D_00159648);
                        }
                        func_08DE18(slotInfo->icon, &rect, color);
                    }
                }
            }
        }
        if (D_0015962C >= 0) {
            func_08EF20(cursor, 1);
            cursorColor = func_093380(D_00159670);
            func_08FCC8(cursor, 2, 0, 0, 1.0f, 1.0f, 0.0f, cursorColor, 0.0f);
            func_08EF20(cursor, 0);
        }
    }
    func_0B2FA0();
}
