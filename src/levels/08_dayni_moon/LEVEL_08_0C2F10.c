/* RAC5 role
 * Symbol: func_0C2F10
 * Name: DrawProgressPanel
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: medium
 * Behavior: Draws a panel with two gauges for one player index. The first
 *   bar shows a current amount against its maximum, limited to a ratio of 100
 *   and at least two pixels wide while something is left; the second bar shows
 *   how far a value has advanced between a lower and an upper bound. A text
 *   with the current and maximum amounts is drawn last. Returns nothing.
 * Evidence: D_002456C0 and D_002456B8 are rounded up and printed with one
 *   format string by sprintf, and their ratio scales the width that
 *   func_0B2FD8 returns. D_002456C8, D_002456D0 and D_002456D8 give the second
 *   ratio, D_002456E0 its color. What the second value counts is not
 *   established. The ignored limit of the second ratio is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C2F10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C2F10 */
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

extern float D_002456C0[];
extern float D_002456B8[];
extern int D_002456C8[];
extern int D_002456D0[];
extern int D_002456D8[];
extern u32 D_002456E0[];
extern char D_0025BDE8[];
extern UiManager D_002843D0;

extern void *func_0BFC40(int kind);
extern void func_0B37B8(int index, void *value);
extern void func_0B93E0(int id, u32 color, float zero);
extern int func_0B9040(u32 id, void *out, float zero);
extern void func_0B9D38(int id, int a, int b, int c, u32 field,
                        float x, float y, float z, float w);
extern void func_0B6DE8(short x, short y, short right, short bottom, u32 color);
extern float ceilf(float value);
extern int func_0B2FD8(const UiRect *rect);
extern void func_0B6E78(float xscale, float yscale,
                        short x, short y, short right, short bottom,
                        u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern void func_0B35D8(u32 value);
extern int sprintf(char *dst, const char *format, ...);
extern int func_0B2F78(const UiRect *rect);
extern void func_0B50C8(short x, short bottom, char *text);

static __inline__ float RankRatio(u32 points, u32 lower, u32 upper)
{
    return (float)(points - lower) / ((float)(upper - lower) + 0.0001f);
}

static __inline__ float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

void func_0C2F10(int index, const PanelInput *input)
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

    func_0B37B8(index, func_0BFC40(2));
    func_0B93E0(0x0f, 0xffffffffu, 0.0f);
    func_0B9040(0x48, &rect, 0.0f);
    func_0B9D38(0x48, 0, 0, 0, input->color, 1.0f, 1.0f, 0.0f, 0.0f);

    func_0B6DE8(rect.x - 1, rect.y - 1, rect.right + 1, rect.bottom + 2, 0xa0202020u);
    func_0B6DE8(rect.x, rect.y, rect.right, rect.bottom, 0xff000000u);

    current = (int)ceilf(D_002456C0[index]);
    total = (int)ceilf(D_002456B8[index]);
    ratio = (float)(u32)current / (float)(u32)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = ratio * (func_0B2FD8(&rect) - 2);
    if (D_002456C0[index] > 0.0f && filled < 2)
        filled = 2;

    func_0B6E78(1.0f, 1.0f, rect.x + 1, rect.y, rect.x + filled, rect.bottom,
                0xff09a5d0u, 0xff1c35ffu, 0xff09a5d0u, 0xff1c35ffu, 0.0f);
    if (D_002456B8[index] < 100.0f)
        func_0B6DE8(rect.x + filled, rect.y, rect.right, rect.bottom, 0x20000000u);

    func_0B9040(0x47, &rect2, 0.0f);
    func_0B6DE8(rect2.x - 1, rect2.y - 1, rect2.right + 1, rect2.bottom + 2, 0xa0202020u);
    func_0B6DE8(rect2.x, rect2.y, rect2.right, rect2.bottom, 0xff000000u);

    rank = RankRatio(D_002456D8[index], D_002456C8[index], D_002456D0[index]);
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(rank);
    right = rect2.x + (short)(func_0B2FD8(&rect2) * rank);
    rect2.right = rect2.x != right ? right : right + 2;
    func_0B6E78(1.0f, 1.0f, rect2.x + 1, rect2.y, rect2.right - 1, rect2.bottom,
                D_002456E0[index], 0xff60ffffu, D_002456E0[index], 0xff60ffffu, 0.0f);

    func_0B9040(0x49, &rect, 0.0f);
    if (&D_002843D0) {
        sprintf(text, D_0025BDE8, current, total);
        func_0B35D8(input->color);
        func_0B50C8(func_0B2F78(&rect), rect.bottom, text);
    }
}
