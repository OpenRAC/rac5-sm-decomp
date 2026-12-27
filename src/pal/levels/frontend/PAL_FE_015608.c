/* RAC5 role
 * Symbol: func_PAL_FE_015608
 * Name: DrawLanguageMenu
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Draws the background, hints, selected language name and a grid of icons with a pulsing selection.
 * Evidence: The icon and language tables share a four-column index. Only the selected icon uses the fade color.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015608
 */

extern int D_PAL_FE_000313F8;
extern int D_PAL_FE_000313FC;
typedef unsigned int u32;
typedef struct {
    int x0, y0, x1, y1;
} Rect;

extern char D_PAL_FE_000313D0[];
extern void func_00E538(short, short, short, short, float, float, float, u32, u32, u32, u32);
extern void func_00B8F0(void *);
extern int func_010018(u32, Rect *, float);
extern int func_00B5E0(Rect *);
extern int func_00B610(Rect *);
extern char *func_01F778(int);
extern void func_00CFE0(short, short, char *);
extern void func_00D618(float, float, float, float, short, short, u32, char *);
extern int func_PAL_FE_015338(int column, int row);
extern int func_PAL_FE_0152F8(int column, int row);
extern u32 func_011FD8(void *);
extern void func_00EE60(int, void *, int);

void func_PAL_FE_015608(void)
{
    Rect rect;
    unsigned int x, y;
    int icon;
    u32 color;
    short cx, cy;
    char *label;

    func_00E538(-32, -96, 512, 376, 1.0f, 1.0f, 0.0f,
                0xFF401010, 0xFF301010, 0xFF050500, 0xFF010100);
    func_00B8F0((void *)-1);
    func_010018(0x297, &rect, 0.0f);
    func_00CFE0(func_00B5E0(&rect), rect.y1, func_01F778(0x16AC));
    func_010018(0x295, &rect, 0.0f);
    cx = func_00B5E0(&rect);
    cy = func_00B610(&rect);
    label = func_01F778(0x16AD);
    func_00D618(0.9f, 0.9f, 0.8f, 0.8f, cx, cy, 450, label);
    func_010018(0x298, &rect, 0.0f);
    func_00CFE0(func_00B5E0(&rect), rect.y1, func_01F778(0x1654));
    func_010018(0x294, &rect, 0.0f);
    func_00CFE0(func_00B5E0(&rect), rect.y1,
                func_01F778(func_PAL_FE_015338(D_PAL_FE_000313F8, D_PAL_FE_000313FC)));

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            icon = func_PAL_FE_0152F8(x, y);
            if (icon) {
                func_010018(0x284 + x * 4 + y, &rect, 0.0f);
                color = 0xFFFFFFFF;
                if (x == D_PAL_FE_000313F8 && y == D_PAL_FE_000313FC)
                    color = func_011FD8(D_PAL_FE_000313D0);
                func_00EE60(icon, &rect, color);
            }
        }
    }
}
