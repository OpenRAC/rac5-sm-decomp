/* RAC5 role
 * Symbol: func_0AEDE8
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against its maximum, limited to a ratio of 100
 *   and at least two pixels wide while something is left; the second bar shows
 *   how far a value has advanced between a lower and an upper bound. A text
 *   with the current and maximum amounts is drawn last. Returns nothing.
 * Evidence: D_001CFC00 and D_001CFBF8 are rounded up and printed with one
 *   format string by sprintf, and their ratio scales the width that
 *   func_09F450 returns. D_001CFC08, D_001CFC10 and D_001CFC18 give the second
 *   ratio, D_001CFC20 its color. What the second value counts is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AEDE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AEDE8 */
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

extern float D_001CFC00[];
extern float D_001CFBF8[];
extern int D_001CFC08[];
extern int D_001CFC10[];
extern int D_001CFC18[];
extern u32 D_001CFC20[];
extern char D_001E52E8[];
extern UiManager D_002025C0;

extern void *func_0ABC48(int kind);
extern void func_09FBF0(int index, void *value);
extern void func_0A5818(int id, u32 color, float zero);
extern int func_0A5478(u32 id, void *out, float zero);
extern void func_0A6170(int id, int a, int b, int c, u32 field,
                        float x, float y, float z, float w);
extern void func_0A3220(short x, short y, short right, short bottom, u32 color);
extern float ceilf(float value);
extern int func_09F450(const UiRect *rect);
extern void func_0A32B0(float xscale, float yscale,
                        short x, short y, short right, short bottom,
                        u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern void func_09FA10(u32 value);
extern int sprintf(char *dst, const char *format, ...);
extern int func_09F3F0(const UiRect *rect);
extern void func_0A1500(short x, short bottom, char *text);

static __inline__ float RankRatio(u32 points, u32 lower, u32 upper)
{
    return (float)(points - lower) / ((float)(upper - lower) + 0.0001f);
}

static __inline__ float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

void func_0AEDE8(int index, const PanelInput *input)
{
    UiRect rect;
    UiRect rect2;
    char text[64];
    int current;
    int total;
    int filled;
    int right;
    float ratio;
    float rank;

    func_09FBF0(index, func_0ABC48(2));
    func_0A5818(0x0f, 0xffffffffu, 0.0f);
    func_0A5478(0x48, &rect, 0.0f);
    func_0A6170(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);

    func_0A3220(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020u);
    func_0A3220(rect.x, rect.y, rect.right, rect.bottom, 0xff000000u);

    current = (int)ceilf(D_001CFC00[index]);
    total = (int)ceilf(D_001CFBF8[index]);
    ratio = (float)(u32)current / (float)(u32)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_09F450(&rect) - 2);
    if (D_001CFC00[index] > 0.0f && filled < 2)
        filled = 2;

    func_0A32B0(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0u, 0xff1c35ffu, 0xff09a5d0u, 0xff1c35ffu, 0.0f);
    if (D_001CFBF8[index] < 100.0f)
        func_0A3220(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000u);

    func_0A5478(0x47, &rect2, 0.0f);
    func_0A3220(rect2.x - 1, rect2.y - 1, rect2.right + 1, rect2.bottom + 2, 0xa0202020u);
    func_0A3220(rect2.x, rect2.y, rect2.right, rect2.bottom, 0xff000000u);

    rank = RankRatio(D_001CFC18[index], D_001CFC08[index], D_001CFC10[index]);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(rank);
    right = rect2.x + (short)(func_09F450(&rect2) * rank);
    rect2.right = rect2.x != right ? right : right + 2;
    func_0A32B0(1.0f, 1.0f, rect2.x + 1, rect2.y, rect2.right - 1, rect2.bottom,
                D_001CFC20[index], 0xff60ffffu, D_001CFC20[index], 0xff60ffffu, 0.0f);

    func_0A5478(0x49, &rect, 0.0f);
    if (&D_002025C0) {
        sprintf(text, D_001E52E8, current, total);
        func_09FA10(input->color);
        func_0A1500(func_09F3F0(&rect), rect.bottom, text);
    }
}
