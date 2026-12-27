/* RAC5 role
 * Symbol: func_0C1CA8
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
 * Evidence: D_001B3C98 holds the item numbers by row and column, D_001B3CD8
 *   and D_001B3CD4 are the selected cell, and func_0C1030 draws the turning
 *   preview of the same cell at the end. func_021710 and func_021758 return
 *   the owned and the fixed record, whose fields go to two texts and to a
 *   gauge through func_095FF8. That the items are weapons is inferred from the
 *   level, ammunition and experience fields; the meaning of the page flag
 *   D_001B3CE8 is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0C2A00
 */

/* LEVEL_18.REL:0x0C2A00 */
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
extern Settings *D_001A2F34;
extern "C" {
extern int D_001B3CD8;
extern int D_001B3CD4;
extern int D_001B3CE0;
extern int D_001B3CDC;
extern unsigned char D_001B3CE8;
extern int D_001B3C98[3][5];
extern char D_001B3CF8[];
extern char D_001B3D20[];
extern Player D_001E4410;
extern TextBox D_0027B060;
extern char D_001CA9F8[];

extern int sprintf(char *out, const char *format, ...);
extern void func_020DA0(Player *player, char *out, int item, unsigned int level, unsigned int length);
extern Owned *func_021710(unsigned int item, int slot);
extern Info *func_021758(unsigned int item, int slot);
extern long func_021810(int item, int slot);
extern Mod *func_021A48(unsigned int mod);
extern int func_021BB0(int item, int mod, int slot);
extern unsigned int func_021C28(unsigned int item, int index);
extern int func_021CA8(int item, int mod, int slot);
extern int func_021ED8(unsigned int item, int slot);
extern int func_021F00(int item, int slot);
extern int func_095D20(Rect *rect);
extern int func_095D80(Rect *rect);
extern void func_095F30(Rect *rect, short x, short y);
extern int func_095FF8(float part, Rect *rect);
extern void func_096360(unsigned int color);
extern void func_096370(unsigned int color);
extern void func_096380(unsigned char value);
extern void func_096FC0(short x, short y, char *text);
extern void func_097258(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0975A8(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y, float wide_x, float wide_y);
extern void func_097E90(short x, short y, char *text);
extern void func_098148(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0987F8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098C00(TextBox *box);
extern void func_099C40(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09AC50(int icon, Rect *rect, unsigned int color);
extern int func_09BD58(unsigned int id, int enable);
extern int func_09BE08(unsigned int id, Rect *out, float value);
extern void func_09C1A8(int list, unsigned int color, float angle);
extern void func_09CB00(unsigned int id, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle,
                        unsigned int color, float amount);
extern int func_0A0430(char *blend);
extern void func_0C1030(void);
extern void func_10DE30(char *text, unsigned int length);
extern char *func_10DFE0(int id);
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

extern "C" void func_0C1CA8(void)
{
    Rect rect;
    char text[256];
    float scale;
    int selected = 0x44D + D_001B3CD4 + D_001B3CD8 * 5;
    int marked = 0x45D + D_001B3CDC + D_001B3CE0 * 5;
    int item = D_001B3C98[D_001B3CD8][D_001B3CD4];

    func_09BD58(0x44A, D_001B3CE8);
    for (unsigned int row = 0; row < 3; row++) {
        for (unsigned int column = 0; column < 5; column++) {
            if (column + row * 5 >= 13)
                func_09BD58(0x44D + column + row * 5, 0);
            else
                func_09BD58(0x44D + column + row * 5, D_001B3CE8 ^ 1);
        }
    }
    func_09BD58(selected, 0);
    func_09BD58(0x585, 0);
    func_09C1A8(72, 0xFFFFFFFF, 0.0f);
    func_09BD58(selected, 1);
    func_09BD58(0x585, 1);
    if (D_001B3CE8 == 0) {
        func_096360(func_0A0430(D_001B3CF8));
        func_09CB00(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }

    scale = 1.0f;
    func_09BE08(0x2EF, &rect, 0.0f);
    switch (D_001A2F34->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_096370(0xFFFFFFFF);
    func_09BE08(0x2EC, &rect, 0.0f);
    func_097E90(func_095D20(&rect), rect.bottom, func_10DFE0(0x15F0));
    func_09BE08(0x2EA, &rect, 0.0f);
    func_097258(rect.left, rect.bottom, func_10DFE0(0x15F8), scale, scale);
    func_09BE08(0x2EB, &rect, 0.0f);
    func_0987F8(rect.right, rect.bottom, func_10DFE0(0x15FB), scale, scale);
    if (item == 0 || func_021ED8(item, -1) == 0 || func_021F00(item, -1) != 0)
        func_096370(0xFF808080);
    func_09BE08(0x2E9, &rect, 0.0f);
    func_097258(rect.left, rect.bottom, func_10DFE0(0x15F7), scale, scale);
    func_09BE08(0x2E8, &rect, 0.0f);
    func_098148(func_095D20(&rect), rect.bottom, func_10DFE0(0x15F9), scale, scale);
    func_096370(0xFFFFFFFF);

    if (item != 0 && func_021ED8(item, -1) != 0 && func_021F00(item, -1) == 0) {
        Player *player = &D_001E4410;
        Owned *owned = func_021710(item, player->slot);
        Info *info = func_021758(item, -1);

        if (owned != 0 && info != 0) {
            float name_scale;
            Rect bar;
            Rect *gauge;
            int mod;
            unsigned int color;

            func_09BE08(0x2F0, &rect, 0.0f);
            func_020DA0(player, text, item, owned->level, 256);
            func_10DE30(text, 64);
            if (owned->level >= 3) {
                func_096370(0xFFFFFF89);
                func_096380(0);
            }
            name_scale = 1.0f;
            if (owned->level >= 3)
                name_scale = 0.68f;
            func_097258(rect.left, rect.bottom, text, name_scale, name_scale);
            if (owned->level >= 3) {
                func_096370(0xFFFFFFFF);
                func_096380(1);
            }
            if (info->ammo != 0) {
                func_09BE08(0x2ED, &rect, 0.0f);
                sprintf(text, D_001CA9F8, func_10DFE0(0x15FE), owned->ammo, info->ammo);
                func_096FC0(rect.left, rect.bottom, text);
            }

            func_09BE08(0x2EE, &rect, 0.0f);
            gauge = &bar;
            *gauge = rect;
            func_095F30(gauge, 2, 2);
            if (info->experience != 0) {
                bar.right = func_095FF8((float)owned->experience / (float)info->experience, gauge);
                func_099C40(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_09BE08(0x2F1, &rect, 0.0f);
                sprintf(text, D_001CA9F8, func_10DFE0(0x15FF), owned->experience, info->experience);
                func_10DE30(text, 64);
                func_0975A8(rect.left, rect.bottom, func_095D80(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_095FF8(1.0f, gauge);
                func_099C40(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_001B3CE8 != 0) {
                D_0027B060.text = func_10DFE0(info->text);
                func_098C00(&D_0027B060);
            }

            mod = func_021C28(item, 0);
            if (func_021BB0(item, mod, player->slot) != 0) {
                if (func_021CA8(item, mod, player->slot) != 0)
                    color = func_021A48(mod)->color;
                else
                    color = func_021A48(mod)->color & 0x33FFFFFF;
                func_09BE08(0x2E5, &rect, 0.0f);
                func_09AC50(59, &rect, PackColor(color));
            }
            mod = func_021C28(item, 1);
            if (func_021BB0(item, mod, player->slot) != 0) {
                if (func_021CA8(item, mod, player->slot) != 0)
                    color = func_021A48(mod)->color;
                else
                    color = func_021A48(mod)->color & 0x33FFFFFF;
                func_09BE08(0x2E6, &rect, 0.0f);
                func_09AC50(60, &rect, PackColor(color));
            }
            mod = func_021C28(item, 2);
            if (func_021BB0(item, mod, player->slot) != 0) {
                if (func_021CA8(item, mod, player->slot) != 0)
                    color = func_021A48(mod)->color;
                else
                    color = func_021A48(mod)->color & 0x33FFFFFF;
                func_09BE08(0x2E7, &rect, 0.0f);
                func_09AC50(61, &rect, PackColor(color));
            }
        }
    }

    if (D_001B3CE8 == 0) {
        for (unsigned int row = 0; row < 3; row++) {
            for (unsigned int column = 0; column < 5; column++) {
                int shown = D_001B3C98[row][column];

                if (shown == 0)
                    continue;
                Info *info = func_021758(shown, -1);
                if (info == 0)
                    continue;
                if (func_021ED8(shown, -1) == 0)
                    continue;
                if (func_021F00(shown, -1) != 0)
                    continue;
                func_09BE08(0x2D5 + column + row * 5, &rect, 0.0f);
                if (func_021810(shown, -1) != 0) {
                    short filled = func_021710(shown, D_001E4410.slot)->experience * 25 / info->experience;

                    filled = Clamp<short>(filled, 0, 25);
                    func_099C40(rect.left + 7, rect.top + 36, rect.left + 7 + filled, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                } else {
                    func_099C40(rect.left + 7, rect.top + 36, rect.left + 32, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                }
                unsigned int color = 0xFFFFFFFF;
                if (column == D_001B3CD4 && row == D_001B3CD8)
                    color = func_0A0430(D_001B3CF8);
                func_09AC50(info->icon, &rect, color);
            }
        }
        if (D_001B3CDC >= 0) {
            func_09BD58(marked, 1);
            unsigned int color = func_0A0430(D_001B3D20);
            func_09CB00(marked, 2, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
            func_09BD58(marked, 0);
        }
    }
    func_0C1030();
}
