/* RAC5 role
 * Symbol: func_0986C0
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against its maximum, limited to a ratio of 100
 *   and at least two pixels wide while something is left; the second bar shows
 *   how far a value has advanced between a lower and an upper bound. A text
 *   with the current and maximum amounts is drawn last. Returns nothing.
 * Evidence: D_00151480 and D_00151478 are rounded up and printed with one
 *   format string by sprintf, and their ratio scales the width that
 *   func_088FA8 returns. D_00151488, D_00151490 and D_00151498 give the second
 *   ratio, D_001514A0 its color. What the second value counts is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0986C0, LEVEL_21.REL + 0x0986C0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0986C0 */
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

extern float D_00151480[];
extern float D_00151478[];
extern int D_00151488[];
extern int D_00151490[];
extern int D_00151498[];
extern u32 D_001514A0[];
extern char D_001668E8[];
extern UiManager D_0017D2C0;

extern void *func_095420(int kind);
extern void func_089748(int index, void *value);
extern void func_08F370(int id, u32 color, float zero);
extern int func_08EFD0(u32 id, void *out, float zero);
extern void func_08FCC8(int id, int a, int b, int c, u32 field,
                        float x, float y, float z, float w);
extern void func_08CD78(short x, short y, short right, short bottom, u32 color);
extern float ceilf(float value);
extern int func_088FA8(const UiRect *rect);
extern void func_08CE08(float xscale, float yscale,
                        short x, short y, short right, short bottom,
                        u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern void func_089568(u32 value);
extern int sprintf(char *dst, const char *format, ...);
extern int func_088F48(const UiRect *rect);
extern void func_08B058(short x, short bottom, char *text);

static __inline__ float RankRatio(u32 points, u32 lower, u32 upper)
{
    return (float)(points - lower) / ((float)(upper - lower) + 0.0001f);
}

static __inline__ float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

void func_0986C0(int index, const PanelInput *input)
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

    func_089748(index, func_095420(2));
    func_08F370(0x0f, 0xffffffffu, 0.0f);
    func_08EFD0(0x48, &rect, 0.0f);
    func_08FCC8(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);

    func_08CD78(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020u);
    func_08CD78(rect.x, rect.y, rect.right, rect.bottom, 0xff000000u);

    current = (int)ceilf(D_00151480[index]);
    total = (int)ceilf(D_00151478[index]);
    ratio = (float)(u32)current / (float)(u32)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_088FA8(&rect) - 2);
    if (D_00151480[index] > 0.0f && filled < 2)
        filled = 2;

    func_08CE08(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0u, 0xff1c35ffu, 0xff09a5d0u, 0xff1c35ffu, 0.0f);
    if (D_00151478[index] < 100.0f)
        func_08CD78(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000u);

    func_08EFD0(0x47, &rect2, 0.0f);
    func_08CD78(rect2.x - 1, rect2.y - 1, rect2.right + 1, rect2.bottom + 2, 0xa0202020u);
    func_08CD78(rect2.x, rect2.y, rect2.right, rect2.bottom, 0xff000000u);

    rank = RankRatio(D_00151498[index], D_00151488[index], D_00151490[index]);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(rank);
    right = rect2.x + (short)(func_088FA8(&rect2) * rank);
    rect2.right = rect2.x != right ? right : right + 2;
    func_08CE08(1.0f, 1.0f, rect2.x + 1, rect2.y, rect2.right - 1, rect2.bottom,
                D_001514A0[index], 0xff60ffffu, D_001514A0[index], 0xff60ffffu, 0.0f);

    func_08EFD0(0x49, &rect, 0.0f);
    if (&D_0017D2C0) {
        sprintf(text, D_001668E8, current, total);
        func_089568(input->color);
        func_08B058(func_088F48(&rect), rect.bottom, text);
    }
}
