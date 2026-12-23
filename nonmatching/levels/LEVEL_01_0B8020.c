/* RAC5 role
 * Symbol: func_0B8020
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against its maximum, limited to a ratio of
 *   100 and at least two pixels wide while something is left; the second
 *   bar shows how far a value has advanced between a lower and an upper
 *   bound. A text with the current and maximum amounts is drawn last.
 *   Returns nothing.
 * Evidence: D_001FC800 and D_001FC7F8 are rounded up and printed with one
 *   format string by sprintf, and their ratio scales the width that
 *   func_0A86E0 returns. D_001FC808, D_001FC810 and D_001FC818 give the
 *   second ratio, D_001FC820 its color. What the second value counts is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B8020; 15 USA placements
 */

/* USA LEVEL_01.REL:0x0B8020, 1396 bytes, 15 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1396 bytes; 27 differing words by position, 23 after alignment; first difference
 * +0x1D4. No matching credit.
 * Remaining difference: registers and order around the second bar. A test of the second
 * ratio against 0.0 and 1.0 whose result nobody reads makes the body exact; retail loads
 * both constants anyway for the next calls, so it shows no instruction of the test (blocker
 * 19). LEVEL_16:0x0A7060 is the same function in the multiplayer modules.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x0B8020 -- draws a two-bar progress panel: a filled gauge from the current and total counts, a second ratio bar, and a "current / total" text label. */
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int right;
    int bottom;
} UiRect;

typedef struct {
    char unused[0x970];
    float progress;
} UiManager;

typedef struct {
    char unused[0x18];
    u32 color;
} PanelInput;

extern float D_001FC800[];
extern float D_001FC7F8[];
extern int D_001FC808[];
extern int D_001FC810[];
extern int D_001FC818[];
extern u32 D_001FC820[];
extern char D_00212168[];
extern UiManager D_00235140;

extern void *func_0B4E68(int kind);
extern void func_0A8E80(int index, void *value);
extern void func_0AEAA8(int id, u32 color, float zero);
extern int func_0AE708(u32 id, void *out, float zero);
extern void func_0AF400(int id, int a, int b, int c, u32 field,
                        float x, float y, float z, float w);
extern void func_0AC4B0(short x, short y, short right, short bottom, u32 color);
extern float ceilf(float value);
extern int func_0A86E0(const UiRect *rect);
extern void func_0AC540(float xscale, float yscale,
                        short x, short y, short right, short bottom,
                        u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern void func_0A8CA0(u32 value);
extern int sprintf(char *dst, const char *format, ...);
extern int func_0A8680(const UiRect *rect);
extern void func_0AA790(short x, short bottom, char *text);

static __inline__ float RankRatio(u32 points, u32 lower, u32 upper)
{
    return (float)(points - lower) / ((float)(upper - lower) + 0.0001f);
}

void func_0B8020(int index, const PanelInput *input)
{
    UiRect rect;
    UiRect rect2;
    char text[64];
    int current;
    int total;
    int filled;
    int right;
    float ratio;

    func_0A8E80(index, func_0B4E68(2));
    func_0AEAA8(0x0f, 0xffffffffu, 0.0f);
    func_0AE708(0x48, &rect, 0.0f);
    func_0AF400(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);

    func_0AC4B0(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020u);
    func_0AC4B0(rect.x, rect.y, rect.right, rect.bottom, 0xff000000u);

    current = (int)ceilf(D_001FC800[index]);
    total = (int)ceilf(D_001FC7F8[index]);
    ratio = (float)(u32)current / (float)(u32)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_0A86E0(&rect) - 2);
    if (D_001FC800[index] > 0.0f && filled < 2)
        filled = 2;

    func_0AC540(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0u, 0xff1c35ffu, 0xff09a5d0u, 0xff1c35ffu, 0.0f);
    if (D_001FC7F8[index] < 100.0f)
        func_0AC4B0(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000u);

    func_0AE708(0x47, &rect2, 0.0f);
    func_0AC4B0(rect2.x - 1, rect2.y - 1, rect2.right + 1, rect2.bottom + 2, 0xa0202020u);
    func_0AC4B0(rect2.x, rect2.y, rect2.right, rect2.bottom, 0xff000000u);

    ratio = RankRatio(D_001FC818[index], D_001FC808[index], D_001FC810[index]);
    right = rect2.x + (short)(func_0A86E0(&rect2) * ratio);
    rect2.right = rect2.x != right ? right : right + 2;
    func_0AC540(1.0f, 1.0f, rect2.x + 1, rect2.y, rect2.right - 1, rect2.bottom,
                D_001FC820[index], 0xff60ffffu, D_001FC820[index], 0xff60ffffu, 0.0f);

    func_0AE708(0x49, &rect, 0.0f);
    if (&D_00235140) {
        sprintf(text, D_00212168, current, total);
        func_0A8CA0(input->color);
        func_0AA790(func_0A8680(&rect), rect.bottom, text);
    }
}
