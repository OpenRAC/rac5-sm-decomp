/* RAC5 role
 * Symbol: func_0C2210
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
 * Evidence: D_001A5E18 holds the item numbers by row and column, D_001A5E58
 *   and D_001A5E54 are the selected cell, and func_0C1598 draws the turning
 *   preview of the same cell at the end. func_021A48 and func_021A90 return
 *   the owned and the fixed record, whose fields go to two texts and to a
 *   gauge through func_0964E0. That the items are weapons is inferred from the
 *   level, ammunition and experience fields; the meaning of the page flag
 *   D_001A5E68 is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C2F68
 */

/* LEVEL_17.REL:0x0C2F68 */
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
extern Settings *D_001950B4;
extern "C" {
extern int D_001A5E58;
extern int D_001A5E54;
extern int D_001A5E60;
extern int D_001A5E5C;
extern unsigned char D_001A5E68;
extern int D_001A5E18[3][5];
extern char D_001A5E78[];
extern char D_001A5EA0[];
extern Player D_001D5390;
extern TextBox D_0026BFE0;
extern char D_001BC8F8[];

extern int sprintf(char *out, const char *format, ...);
extern void func_0210D8(Player *player, char *out, int item, unsigned int level, unsigned int length);
extern Owned *func_021A48(unsigned int item, int slot);
extern Info *func_021A90(unsigned int item, int slot);
extern long func_021B48(int item, int slot);
extern Mod *func_021D80(unsigned int mod);
extern int func_021EE8(int item, int mod, int slot);
extern unsigned int func_021F60(unsigned int item, int index);
extern int func_021FE0(int item, int mod, int slot);
extern int func_022210(unsigned int item, int slot);
extern int func_022238(int item, int slot);
extern int func_096208(Rect *rect);
extern int func_096268(Rect *rect);
extern void func_096418(Rect *rect, short x, short y);
extern int func_0964E0(float part, Rect *rect);
extern void func_096848(unsigned int color);
extern void func_096858(unsigned int color);
extern void func_096868(unsigned char value);
extern void func_0974A8(short x, short y, char *text);
extern void func_097740(short x, short y, char *text, float scale_x, float scale_y);
extern void func_097A90(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y, float wide_x, float wide_y);
extern void func_098378(short x, short y, char *text);
extern void func_098630(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098CE0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0990E8(TextBox *box);
extern void func_09A128(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09B138(int icon, Rect *rect, unsigned int color);
extern int func_09C240(unsigned int id, int enable);
extern int func_09C2F0(unsigned int id, Rect *out, float value);
extern void func_09C690(int list, unsigned int color, float angle);
extern void func_09CFE8(unsigned int id, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle,
                        unsigned int color, float amount);
extern int func_0A0918(char *blend);
extern void func_0C1598(void);
extern void func_10E6F8(char *text, unsigned int length);
extern char *func_10E8A8(int id);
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

extern "C" void func_0C2210(void)
{
    Rect rect;
    char text[256];
    float scale;
    int selected = 0x44D + D_001A5E54 + D_001A5E58 * 5;
    int marked = 0x45D + D_001A5E5C + D_001A5E60 * 5;
    int item = D_001A5E18[D_001A5E58][D_001A5E54];

    func_09C240(0x44A, D_001A5E68);
    for (unsigned int row = 0; row < 3; row++) {
        for (unsigned int column = 0; column < 5; column++) {
            if (column + row * 5 >= 13)
                func_09C240(0x44D + column + row * 5, 0);
            else
                func_09C240(0x44D + column + row * 5, D_001A5E68 ^ 1);
        }
    }
    func_09C240(selected, 0);
    func_09C240(0x585, 0);
    func_09C690(72, 0xFFFFFFFF, 0.0f);
    func_09C240(selected, 1);
    func_09C240(0x585, 1);
    if (D_001A5E68 == 0) {
        func_096848(func_0A0918(D_001A5E78));
        func_09CFE8(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }

    scale = 1.0f;
    func_09C2F0(0x2EF, &rect, 0.0f);
    switch (D_001950B4->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x2EC, &rect, 0.0f);
    func_098378(func_096208(&rect), rect.bottom, func_10E8A8(0x15F0));
    func_09C2F0(0x2EA, &rect, 0.0f);
    func_097740(rect.left, rect.bottom, func_10E8A8(0x15F8), scale, scale);
    func_09C2F0(0x2EB, &rect, 0.0f);
    func_098CE0(rect.right, rect.bottom, func_10E8A8(0x15FB), scale, scale);
    if (item == 0 || func_022210(item, -1) == 0 || func_022238(item, -1) != 0)
        func_096858(0xFF808080);
    func_09C2F0(0x2E9, &rect, 0.0f);
    func_097740(rect.left, rect.bottom, func_10E8A8(0x15F7), scale, scale);
    func_09C2F0(0x2E8, &rect, 0.0f);
    func_098630(func_096208(&rect), rect.bottom, func_10E8A8(0x15F9), scale, scale);
    func_096858(0xFFFFFFFF);

    if (item != 0 && func_022210(item, -1) != 0 && func_022238(item, -1) == 0) {
        Player *player = &D_001D5390;
        Owned *owned = func_021A48(item, player->slot);
        Info *info = func_021A90(item, -1);

        if (owned != 0 && info != 0) {
            float name_scale;
            Rect bar;
            Rect *gauge;
            int mod;
            unsigned int color;

            func_09C2F0(0x2F0, &rect, 0.0f);
            func_0210D8(player, text, item, owned->level, 256);
            func_10E6F8(text, 64);
            if (owned->level >= 3) {
                func_096858(0xFFFFFF89);
                func_096868(0);
            }
            name_scale = 1.0f;
            if (owned->level >= 3)
                name_scale = 0.68f;
            func_097740(rect.left, rect.bottom, text, name_scale, name_scale);
            if (owned->level >= 3) {
                func_096858(0xFFFFFFFF);
                func_096868(1);
            }
            if (info->ammo != 0) {
                func_09C2F0(0x2ED, &rect, 0.0f);
                sprintf(text, D_001BC8F8, func_10E8A8(0x15FE), owned->ammo, info->ammo);
                func_0974A8(rect.left, rect.bottom, text);
            }

            func_09C2F0(0x2EE, &rect, 0.0f);
            gauge = &bar;
            *gauge = rect;
            func_096418(gauge, 2, 2);
            if (info->experience != 0) {
                bar.right = func_0964E0((float)owned->experience / (float)info->experience, gauge);
                func_09A128(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_09C2F0(0x2F1, &rect, 0.0f);
                sprintf(text, D_001BC8F8, func_10E8A8(0x15FF), owned->experience, info->experience);
                func_10E6F8(text, 64);
                func_097A90(rect.left, rect.bottom, func_096268(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_0964E0(1.0f, gauge);
                func_09A128(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_001A5E68 != 0) {
                D_0026BFE0.text = func_10E8A8(info->text);
                func_0990E8(&D_0026BFE0);
            }

            mod = func_021F60(item, 0);
            if (func_021EE8(item, mod, player->slot) != 0) {
                if (func_021FE0(item, mod, player->slot) != 0)
                    color = func_021D80(mod)->color;
                else
                    color = func_021D80(mod)->color & 0x33FFFFFF;
                func_09C2F0(0x2E5, &rect, 0.0f);
                func_09B138(59, &rect, PackColor(color));
            }
            mod = func_021F60(item, 1);
            if (func_021EE8(item, mod, player->slot) != 0) {
                if (func_021FE0(item, mod, player->slot) != 0)
                    color = func_021D80(mod)->color;
                else
                    color = func_021D80(mod)->color & 0x33FFFFFF;
                func_09C2F0(0x2E6, &rect, 0.0f);
                func_09B138(60, &rect, PackColor(color));
            }
            mod = func_021F60(item, 2);
            if (func_021EE8(item, mod, player->slot) != 0) {
                if (func_021FE0(item, mod, player->slot) != 0)
                    color = func_021D80(mod)->color;
                else
                    color = func_021D80(mod)->color & 0x33FFFFFF;
                func_09C2F0(0x2E7, &rect, 0.0f);
                func_09B138(61, &rect, PackColor(color));
            }
        }
    }

    if (D_001A5E68 == 0) {
        for (unsigned int row = 0; row < 3; row++) {
            for (unsigned int column = 0; column < 5; column++) {
                int shown = D_001A5E18[row][column];

                if (shown == 0)
                    continue;
                Info *info = func_021A90(shown, -1);
                if (info == 0)
                    continue;
                if (func_022210(shown, -1) == 0)
                    continue;
                if (func_022238(shown, -1) != 0)
                    continue;
                func_09C2F0(0x2D5 + column + row * 5, &rect, 0.0f);
                if (func_021B48(shown, -1) != 0) {
                    short filled = func_021A48(shown, D_001D5390.slot)->experience * 25 / info->experience;

                    filled = Clamp<short>(filled, 0, 25);
                    func_09A128(rect.left + 7, rect.top + 36, rect.left + 7 + filled, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                } else {
                    func_09A128(rect.left + 7, rect.top + 36, rect.left + 32, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                }
                unsigned int color = 0xFFFFFFFF;
                if (column == D_001A5E54 && row == D_001A5E58)
                    color = func_0A0918(D_001A5E78);
                func_09B138(info->icon, &rect, color);
            }
        }
        if (D_001A5E5C >= 0) {
            func_09C240(marked, 1);
            unsigned int color = func_0A0918(D_001A5EA0);
            func_09CFE8(marked, 2, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
            func_09C240(marked, 0);
        }
    }
    func_0C1598();
}
