/* RAC5 role
 * Symbol: func_0C25A8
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
 * Evidence: D_001B3998 holds the item numbers by row and column, D_001B39D8
 *   and D_001B39D4 are the selected cell, and func_0C1930 draws the turning
 *   preview of the same cell at the end. func_021D08 and func_021D50 return
 *   the owned and the fixed record, whose fields go to two texts and to a
 *   gauge through func_096878. That the items are weapons is inferred from the
 *   level, ammunition and experience fields; the meaning of the page flag
 *   D_001B39E8 is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C3300
 */

/* LEVEL_19.REL:0x0C3300 */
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
extern Settings *D_001A2C34;
extern "C" {
extern int D_001B39D8;
extern int D_001B39D4;
extern int D_001B39E0;
extern int D_001B39DC;
extern unsigned char D_001B39E8;
extern int D_001B3998[3][5];
extern char D_001B39F8[];
extern char D_001B3A20[];
extern Player D_001E4210;
extern TextBox D_0027AE60;
extern char D_001CA678[];

extern int sprintf(char *out, const char *format, ...);
extern void func_021398(Player *player, char *out, int item, unsigned int level, unsigned int length);
extern Owned *func_021D08(unsigned int item, int slot);
extern Info *func_021D50(unsigned int item, int slot);
extern long func_021E08(int item, int slot);
extern Mod *func_022040(unsigned int mod);
extern int func_0221A8(int item, int mod, int slot);
extern unsigned int func_022220(unsigned int item, int index);
extern int func_0222A0(int item, int mod, int slot);
extern int func_0224D0(unsigned int item, int slot);
extern int func_0224F8(int item, int slot);
extern int func_0965A0(Rect *rect);
extern int func_096600(Rect *rect);
extern void func_0967B0(Rect *rect, short x, short y);
extern int func_096878(float part, Rect *rect);
extern void func_096BE0(unsigned int color);
extern void func_096BF0(unsigned int color);
extern void func_096C00(unsigned char value);
extern void func_097840(short x, short y, char *text);
extern void func_097AD8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_097E28(short x, short y, unsigned int width, char *text, float narrow_x, float narrow_y, float wide_x, float wide_y);
extern void func_098710(short x, short y, char *text);
extern void func_0989C8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099078(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099480(TextBox *box);
extern void func_09A4C0(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09B4D0(int icon, Rect *rect, unsigned int color);
extern int func_09C5D8(unsigned int id, int enable);
extern int func_09C688(unsigned int id, Rect *out, float value);
extern void func_09CA28(int list, unsigned int color, float angle);
extern void func_09D380(unsigned int id, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle,
                        unsigned int color, float amount);
extern int func_0A0CB0(char *blend);
extern void func_0C1930(void);
extern void func_10F820(char *text, unsigned int length);
extern char *func_10F9D0(int id);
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

extern "C" void func_0C25A8(void)
{
    Rect rect;
    char text[256];
    float scale;
    int selected = 0x44D + D_001B39D4 + D_001B39D8 * 5;
    int marked = 0x45D + D_001B39DC + D_001B39E0 * 5;
    int item = D_001B3998[D_001B39D8][D_001B39D4];

    func_09C5D8(0x44A, D_001B39E8);
    for (unsigned int row = 0; row < 3; row++) {
        for (unsigned int column = 0; column < 5; column++) {
            if (column + row * 5 >= 13)
                func_09C5D8(0x44D + column + row * 5, 0);
            else
                func_09C5D8(0x44D + column + row * 5, D_001B39E8 ^ 1);
        }
    }
    func_09C5D8(selected, 0);
    func_09C5D8(0x585, 0);
    func_09CA28(72, 0xFFFFFFFF, 0.0f);
    func_09C5D8(selected, 1);
    func_09C5D8(0x585, 1);
    if (D_001B39E8 == 0) {
        func_096BE0(func_0A0CB0(D_001B39F8));
        func_09D380(selected, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    }

    scale = 1.0f;
    func_09C688(0x2EF, &rect, 0.0f);
    switch (D_001A2C34->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x2EC, &rect, 0.0f);
    func_098710(func_0965A0(&rect), rect.bottom, func_10F9D0(0x15F0));
    func_09C688(0x2EA, &rect, 0.0f);
    func_097AD8(rect.left, rect.bottom, func_10F9D0(0x15F8), scale, scale);
    func_09C688(0x2EB, &rect, 0.0f);
    func_099078(rect.right, rect.bottom, func_10F9D0(0x15FB), scale, scale);
    if (item == 0 || func_0224D0(item, -1) == 0 || func_0224F8(item, -1) != 0)
        func_096BF0(0xFF808080);
    func_09C688(0x2E9, &rect, 0.0f);
    func_097AD8(rect.left, rect.bottom, func_10F9D0(0x15F7), scale, scale);
    func_09C688(0x2E8, &rect, 0.0f);
    func_0989C8(func_0965A0(&rect), rect.bottom, func_10F9D0(0x15F9), scale, scale);
    func_096BF0(0xFFFFFFFF);

    if (item != 0 && func_0224D0(item, -1) != 0 && func_0224F8(item, -1) == 0) {
        Player *player = &D_001E4210;
        Owned *owned = func_021D08(item, player->slot);
        Info *info = func_021D50(item, -1);

        if (owned != 0 && info != 0) {
            float name_scale;
            Rect bar;
            Rect *gauge;
            int mod;
            unsigned int color;

            func_09C688(0x2F0, &rect, 0.0f);
            func_021398(player, text, item, owned->level, 256);
            func_10F820(text, 64);
            if (owned->level >= 3) {
                func_096BF0(0xFFFFFF89);
                func_096C00(0);
            }
            name_scale = 1.0f;
            if (owned->level >= 3)
                name_scale = 0.68f;
            func_097AD8(rect.left, rect.bottom, text, name_scale, name_scale);
            if (owned->level >= 3) {
                func_096BF0(0xFFFFFFFF);
                func_096C00(1);
            }
            if (info->ammo != 0) {
                func_09C688(0x2ED, &rect, 0.0f);
                sprintf(text, D_001CA678, func_10F9D0(0x15FE), owned->ammo, info->ammo);
                func_097840(rect.left, rect.bottom, text);
            }

            func_09C688(0x2EE, &rect, 0.0f);
            gauge = &bar;
            *gauge = rect;
            func_0967B0(gauge, 2, 2);
            if (info->experience != 0) {
                bar.right = func_096878((float)owned->experience / (float)info->experience, gauge);
                func_09A4C0(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                func_09C688(0x2F1, &rect, 0.0f);
                sprintf(text, D_001CA678, func_10F9D0(0x15FF), owned->experience, info->experience);
                func_10F820(text, 64);
                func_097E28(rect.left, rect.bottom, func_096600(&rect), text, 0.8f, 0.8f, 0.69f, 0.8f);
            } else {
                bar.right = func_096878(1.0f, gauge);
                func_09A4C0(rect.left, rect.top, bar.right, rect.bottom, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
            }
            if (D_001B39E8 != 0) {
                D_0027AE60.text = func_10F9D0(info->text);
                func_099480(&D_0027AE60);
            }

            mod = func_022220(item, 0);
            if (func_0221A8(item, mod, player->slot) != 0) {
                if (func_0222A0(item, mod, player->slot) != 0)
                    color = func_022040(mod)->color;
                else
                    color = func_022040(mod)->color & 0x33FFFFFF;
                func_09C688(0x2E5, &rect, 0.0f);
                func_09B4D0(59, &rect, PackColor(color));
            }
            mod = func_022220(item, 1);
            if (func_0221A8(item, mod, player->slot) != 0) {
                if (func_0222A0(item, mod, player->slot) != 0)
                    color = func_022040(mod)->color;
                else
                    color = func_022040(mod)->color & 0x33FFFFFF;
                func_09C688(0x2E6, &rect, 0.0f);
                func_09B4D0(60, &rect, PackColor(color));
            }
            mod = func_022220(item, 2);
            if (func_0221A8(item, mod, player->slot) != 0) {
                if (func_0222A0(item, mod, player->slot) != 0)
                    color = func_022040(mod)->color;
                else
                    color = func_022040(mod)->color & 0x33FFFFFF;
                func_09C688(0x2E7, &rect, 0.0f);
                func_09B4D0(61, &rect, PackColor(color));
            }
        }
    }

    if (D_001B39E8 == 0) {
        for (unsigned int row = 0; row < 3; row++) {
            for (unsigned int column = 0; column < 5; column++) {
                int shown = D_001B3998[row][column];

                if (shown == 0)
                    continue;
                Info *info = func_021D50(shown, -1);
                if (info == 0)
                    continue;
                if (func_0224D0(shown, -1) == 0)
                    continue;
                if (func_0224F8(shown, -1) != 0)
                    continue;
                func_09C688(0x2D5 + column + row * 5, &rect, 0.0f);
                if (func_021E08(shown, -1) != 0) {
                    short filled = func_021D08(shown, D_001E4210.slot)->experience * 25 / info->experience;

                    filled = Clamp<short>(filled, 0, 25);
                    func_09A4C0(rect.left + 7, rect.top + 36, rect.left + 7 + filled, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
                } else {
                    func_09A4C0(rect.left + 7, rect.top + 36, rect.left + 32, rect.top + 38, 1.0f, 1.0f, 0.0f, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF, 0xFF60FFFF);
                }
                unsigned int color = 0xFFFFFFFF;
                if (column == D_001B39D4 && row == D_001B39D8)
                    color = func_0A0CB0(D_001B39F8);
                func_09B4D0(info->icon, &rect, color);
            }
        }
        if (D_001B39DC >= 0) {
            func_09C5D8(marked, 1);
            unsigned int color = func_0A0CB0(D_001B3A20);
            func_09D380(marked, 2, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
            func_09C5D8(marked, 0);
        }
    }
    func_0C1930();
}
