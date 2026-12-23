/* RAC5 role
 * Symbol: func_0EE788
 * Name: DrawGaugeBar
 * Kind: descriptive
 * Subsystem: HUD / Gauge
 * Confidence: medium
 * Behavior: Draws the gauge selected by D_000FD588 when its alpha value is
 *   not zero: a border two units larger than the bar rectangle, a background
 *   in a modulated color, then a fill whose height is the current value
 *   divided by the maximum value of the gauge and whose color goes from
 *   0xFF00FFFF to 0xFF0000FF with that ratio. When the marker flag of the
 *   gauge is set, it also draws icon 0x40 at the top of the fill.
 * Evidence: func_085298 and func_085328 draw a flat and a shaded rectangle,
 *   func_081520 returns the height of the rectangle and D_00204978 is divided
 *   by D_00204980. Which gauge this is in the game is not known. One marked
 *   statement of the source is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0EE788; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0EE788 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_000FD588;
extern unsigned int D_0011ABC8[];
extern int D_0011ABD8;
extern int D_0011ABDC;
extern int D_0011ABE0;
extern int D_0011ABE4;
extern unsigned char D_0011ABE8[];
extern float D_00204978[];
extern float D_00204980[];

extern void func_081C38(unsigned int mode, float *offset);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern int func_081520(int *range);
extern unsigned int func_0F9448(float value);
extern void func_085328(short left, short top, short right, short bottom, float scaleX, float scaleY, float scaleZ,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_0862C0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);

static inline unsigned int Modulate(unsigned int c, unsigned int a, unsigned int r, unsigned int g, unsigned int b)
{
    return ((((c >> 24) + 1) * a >> 8) << 24)
        | (((((c >> 16) & 0xFF) + 1) * r >> 8) << 16)
        | (((((c >> 8) & 0xFF) + 1) * g >> 8) << 8)
        | (((c & 0xFF) + 1) * b >> 8);
}

static inline float Clamp01(float v)
{
    return v >= 0.0f ? (v <= 1.0f ? v : 1.0f) : 0.0f;
}

static inline float Mix(int from, int to, float t)
{
    return t * (to - from) + from;
}

void func_0EE788(void)
{
    Rect r;
    int index = D_000FD588;
    unsigned int *alpha = &D_0011ABC8[index];
    unsigned int color;
    float ratio;
    float length;
    float zero;
    int height;

    if (*alpha == 0)
        return;
    func_081C38(index, 0);
    zero = 0.0f;
    r.left = D_0011ABD8;
    r.right = D_0011ABDC;
    r.top = D_0011ABE0;
    r.bottom = D_0011ABE4;
    func_085298(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (*alpha & 0xFF) << 24);
    func_085298(r.left, r.top, r.right, r.bottom, Modulate((*alpha << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_081520(&r.left) - 4;
    ratio = D_00204978[index] / D_00204980[index];
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    length *= ratio;
    color = func_0F9448(Mix(255, 255, ratio)) << 24;
    color |= func_0F9448(Mix(0, 0, ratio)) << 16;
    color |= func_0F9448(Mix(255, 0, ratio)) << 8;
    color |= func_0F9448(Mix(255, 255, ratio));
    height = (int)length + 2;
    func_085328(r.left + 1, r.bottom - height, r.right - 1, r.bottom - 2, 1.0f, 1.0f, zero, color, color, 0xFF00FFFF, 0xFF00FFFF);
    if (D_0011ABE8[index] != 0)
        func_0862C0(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
}
