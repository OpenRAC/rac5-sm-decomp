/* RAC5 role
 * Symbol: func_0AD200
 * Name: DrawWeaponPage
 * Kind: inferred
 * Subsystem: Menu / Weapons
 * Confidence: medium
 * Behavior: Draws the page of a menu with a grid of three rows of five
 *   items. It enables and draws the layout elements of the grid, the texts and
 *   the cursor, and for the selected item its name, its ammunition, an
 *   experience gauge with its text, a description box and up to three
 *   modification icons. While the page flag is clear it also draws the icon
 *   and a small gauge for every item the player has, and marks the current
 *   cells. Returns nothing.
 * Evidence: D_00114EF8 holds the item numbers by row and column, D_00114F38
 *   and D_00114F34 are the selected cell, and func_0AC588 draws the turning
 *   preview of the same cell at the end. func_01EDC8 and func_01EE10 return
 *   the owned and the fixed record, whose fields go to two texts and to a
 *   gauge through func_0816E0. That the items are weapons is inferred from the
 *   level, ammunition and experience fields; the meaning of the page flag
 *   D_00114F48 is unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0ADEE8
 */

/* LEVEL_20.REL:0x0ADEE8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

/* What the player owns of one weapon at its current level. */
typedef struct {
    char pad00[0x3C];
    unsigned int level;
    int ammo;
    unsigned int experience;
} Owned;

/* The fixed data of one weapon at its current level. */
typedef struct {
    char pad00[0x14];
    int text;
    int icon;
    char pad1C[4];
    unsigned int experience;
    char pad24[0x14];
    int ammo;
} Info;

typedef struct {
    char pad00[0x14];
    unsigned int color;
} Mod;

typedef struct {
    char pad00[0xF8];
    int slot;
} Player;

typedef struct {
    char pad00[0x14];
    char *text;
} TextBox;

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_00104194;
extern "C" {
extern int D_00114F38;
extern int D_00114F34;
extern int D_00114F40;
extern int D_00114F3C;
extern unsigned char D_00114F48;
extern int D_00114EF8[3][5];
extern char D_00114F58[];
extern char D_00114F80[];
extern Player D_0013BA10;
extern TextBox D_0019E520;
extern char D_0012A4F8[];

extern int sprintf(char *out, const char *format, ...);
extern void func_01E578(Player *player, char *out, int item, unsigned int level, unsigned int length);
extern Owned *func_01EDC8(unsigned int item, int slot);
extern Info *func_01EE10(unsigned int item, int slot);
extern long func_01EEC8(int item, int slot);
extern Mod *func_01F100(unsigned int mod);
extern int func_01F268(int item, int mod, int slot);
extern unsigned int func_01F2E0(unsigned int item, int index);
extern int func_01F360(int item, int mod, int slot);
extern int func_01F590(unsigned int item, int slot);
extern int func_01F5B8(int item, int slot);
extern int func_081408(Rect *rect);
extern int func_081468(Rect *rect);
extern void func_081618(Rect *rect, short x, short y);
extern int func_0816E0(float part, Rect *rect);
extern void func_081A48(unsigned int color);
extern void func_081A58(unsigned int color);
extern void func_081A68(unsigned char value);
extern void func_0826A8(short x, short y, char *text);
extern void func_082940(short x, short y, char *text, float scale_x, float scale_y);
extern void func_082C90(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y, float wide_x, float wide_y);
extern void func_083578(short x, short y, char *text);
extern void func_083830(short x, short y, char *text, float scale_x, float scale_y);
extern void func_083EE0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0842E8(TextBox *box);
extern void func_085328(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_086338(int icon, Rect *rect, unsigned int color);
extern int func_087440(unsigned int id, int enable);
extern int func_0874F0(unsigned int id, Rect *out, float value);
extern void func_087890(int list, unsigned int color, float angle);
extern void func_0881E8(unsigned int id, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle,
                        unsigned int color, float amount);
extern int func_08BB18(char *blend);
extern void func_0AC588(void);
extern void func_0E1F68(char *text, unsigned int length);
extern char *func_0E2118(int id);
}

static inline unsigned int PackColor(unsigned int color)
{
    unsigned int packed = (color >> 24) << 24;

    packed |= color & 0xFF0000;
    packed |= color & 0xFF00;
    packed |= color & 0xFF;
    return packed;
}

template <class T> static inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

extern "C" void func_0AD200(void)
{
    Rect rect;
    char text[256];
    float scale;
    int selected = 0x44D + D_00114F34 + D_00114F38 * 5;
    int marked = 0x45D + D_00114F3C + D_00114F40 * 5;
    int item = D_00114EF8[D_00114F38][D_00114F34];

    func_087440(0x44A, D_00114F48);
    for (unsigned int row = 0; row < 3; row++) {
        for (unsigned int column = 0; column < 5; column++) {
            if (column + row * 5 >= 13)
                func_087440(0x44D + column + row * 5, 0);
            else
                func_087440(0x44D + column + row * 5, D_00114F48 ^ 1);
        }
    }
    func_087440(selected, 0);
    func_087440(0x585, 0);
    func_087890(72, 0xFFFFFFFF, 0.0f);
    func_087440(selected, 1);
    func_087440(0x585, 1);
    if (D_00114F48 == 0) {
        func_081A48(func_08BB18(D_00114F58));
        func_0881E8(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }

    scale = 1.0f;
    func_0874F0(0x2EF, &rect, 0.0f);
    switch (D_00104194->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x2EC, &rect, 0.0f);
    func_083578(func_081408(&rect), rect.bottom, func_0E2118(0x15F0));
    func_0874F0(0x2EA, &rect, 0.0f);
    func_082940(rect.left, rect.bottom, func_0E2118(0x15F8), scale, scale);
    func_0874F0(0x2EB, &rect, 0.0f);
    func_083EE0(rect.right, rect.bottom, func_0E2118(0x15FB), scale, scale);
    if (item == 0 || func_01F590(item, -1) == 0 || func_01F5B8(item, -1) != 0)
        func_081A58(0xFF808080);
    func_0874F0(0x2E9, &rect, 0.0f);
    func_082940(rect.left, rect.bottom, func_0E2118(0x15F7), scale, scale);
    func_0874F0(0x2E8, &rect, 0.0f);
    func_083830(func_081408(&rect), rect.bottom, func_0E2118(0x15F9), scale, scale);
    func_081A58(0xFFFFFFFF);

    if (item != 0 && func_01F590(item, -1) != 0 && func_01F5B8(item, -1) == 0) {
        Player *player = &D_0013BA10;
        Owned *owned = func_01EDC8(item, player->slot);
        Info *info = func_01EE10(item, -1);

        if (owned != 0 && info != 0) {
            float name_scale;
            Rect bar;
            Rect *gauge;
            int mod;
            unsigned int color;

            func_0874F0(0x2F0, &rect, 0.0f);
            func_01E578(player, text, item, owned->level, 256);
            func_0E1F68(text, 64);
            if (owned->level >= 3) {
                func_081A58(0xFFFFFF89);
                func_081A68(0);
            }
            name_scale = 1.0f;
            if (owned->level >= 3)
                name_scale = 0.68f;
            func_082940(rect.left, rect.bottom, text, name_scale, name_scale);
            if (owned->level >= 3) {
                func_081A58(0xFFFFFFFF);
                func_081A68(1);
            }
            if (info->ammo != 0) {
                func_0874F0(0x2ED, &rect, 0.0f);
                sprintf(text, D_0012A4F8, func_0E2118(0x15FE), owned->ammo, info->ammo);
                func_0826A8(rect.left, rect.bottom, text);
            }

            func_0874F0(0x2EE, &rect, 0.0f);
            gauge = &bar;
            *gauge = rect;
            func_081618(gauge, 2, 2);
            if (info->experience != 0) {
                bar.right = func_0816E0((float)owned->experience / (float)info->experience, gauge);
                func_085328(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_0874F0(0x2F1, &rect, 0.0f);
                sprintf(text, D_0012A4F8, func_0E2118(0x15FF), owned->experience, info->experience);
                func_0E1F68(text, 64);
                func_082C90(rect.left, rect.bottom, func_081468(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_0816E0(1.0f, gauge);
                func_085328(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_00114F48 != 0) {
                D_0019E520.text = func_0E2118(info->text);
                func_0842E8(&D_0019E520);
            }

            mod = func_01F2E0(item, 0);
            if (func_01F268(item, mod, player->slot) != 0) {
                if (func_01F360(item, mod, player->slot) != 0)
                    color = func_01F100(mod)->color;
                else
                    color = func_01F100(mod)->color & 0x33FFFFFF;
                func_0874F0(0x2E5, &rect, 0.0f);
                func_086338(59, &rect, PackColor(color));
            }
            mod = func_01F2E0(item, 1);
            if (func_01F268(item, mod, player->slot) != 0) {
                if (func_01F360(item, mod, player->slot) != 0)
                    color = func_01F100(mod)->color;
                else
                    color = func_01F100(mod)->color & 0x33FFFFFF;
                func_0874F0(0x2E6, &rect, 0.0f);
                func_086338(60, &rect, PackColor(color));
            }
            mod = func_01F2E0(item, 2);
            if (func_01F268(item, mod, player->slot) != 0) {
                if (func_01F360(item, mod, player->slot) != 0)
                    color = func_01F100(mod)->color;
                else
                    color = func_01F100(mod)->color & 0x33FFFFFF;
                func_0874F0(0x2E7, &rect, 0.0f);
                func_086338(61, &rect, PackColor(color));
            }
        }
    }

    if (D_00114F48 == 0) {
        for (unsigned int row = 0; row < 3; row++) {
            for (unsigned int column = 0; column < 5; column++) {
                int shown = D_00114EF8[row][column];

                if (shown == 0)
                    continue;
                Info *info = func_01EE10(shown, -1);
                if (info == 0)
                    continue;
                if (func_01F590(shown, -1) == 0)
                    continue;
                if (func_01F5B8(shown, -1) != 0)
                    continue;
                func_0874F0(0x2D5 + column + row * 5, &rect, 0.0f);
                if (func_01EEC8(shown, -1) != 0) {
                    short filled = func_01EDC8(shown, D_0013BA10.slot)->experience * 25 / info->experience;

                    filled = Clamp<short>(filled, 0, 25);
                    func_085328(rect.left + 7, rect.top + 36, rect.left + 7 + filled, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                } else {
                    func_085328(rect.left + 7, rect.top + 36, rect.left + 32, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                }
                unsigned int color = 0xFFFFFFFF;
                if (column == D_00114F34 && row == D_00114F38)
                    color = func_08BB18(D_00114F58);
                func_086338(info->icon, &rect, color);
            }
        }
        if (D_00114F3C >= 0) {
            func_087440(marked, 1);
            unsigned int color = func_08BB18(D_00114F80);
            func_0881E8(marked, 2, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
            func_087440(marked, 0);
        }
    }
    func_0AC588();
}
