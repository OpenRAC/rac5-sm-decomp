/* RAC5 role
 * Symbol: func_11B3D0
 * Name: DrawGaugeBar
 * Kind: descriptive
 * Subsystem: HUD / Gauge
 * Confidence: medium
 * Behavior: Draws the gauge selected by D_0019C320 when its alpha value is
 *   not zero: a border two units larger than the bar rectangle, a background
 *   in a modulated color, then a fill whose height is the current value
 *   divided by the maximum value of the gauge and whose color goes from
 *   0xFF00FFFF to 0xFF0000FF with that ratio. When the marker flag of the
 *   gauge is set, it also draws icon 0x40 at the top of the fill.
 * Evidence: func_099BB0 and func_099C40 draw a flat and a shaded rectangle,
 *   func_095E38 returns the height of the rectangle and D_002E17A0 is divided
 *   by D_002E17A8. Which gauge this is in the game is not known. One marked
 *   statement of the source is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11B3D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11B3D0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0019C320;
extern unsigned int D_001B99A8[];
extern int D_001B99B8;
extern int D_001B99BC;
extern int D_001B99C0;
extern int D_001B99C4;
extern unsigned char D_001B99C8[];
extern float D_002E17A0[];
extern float D_002E17A8[];

extern void func_096550(unsigned int mode, float *offset);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern int func_095E38(int *range);
extern unsigned int func_1981B8(float value);
extern void func_099C40(short left, short top, short right, short bottom, float scaleX, float scaleY, float scaleZ,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09ABD8(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);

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

void func_11B3D0(void)
{
    Rect r;
    int index = D_0019C320;
    unsigned int *alpha = &D_001B99A8[index];
    unsigned int color;
    float ratio;
    float length;
    float zero;
    int height;

    if (*alpha == 0)
        return;
    func_096550(index, 0);
    zero = 0.0f;
    r.left = D_001B99B8;
    r.right = D_001B99BC;
    r.top = D_001B99C0;
    r.bottom = D_001B99C4;
    func_099BB0(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (*alpha & 0xFF) << 24);
    func_099BB0(r.left, r.top, r.right, r.bottom, Modulate((*alpha << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_095E38(&r.left) - 4;
    ratio = D_002E17A0[index] / D_002E17A8[index];
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    length *= ratio;
    color = func_1981B8(Mix(255, 255, ratio)) << 24;
    color |= func_1981B8(Mix(0, 0, ratio)) << 16;
    color |= func_1981B8(Mix(255, 0, ratio)) << 8;
    color |= func_1981B8(Mix(255, 255, ratio));
    height = (int)length + 2;
    func_099C40(r.left + 1, r.bottom - height, r.right - 1, r.bottom - 2, 1.0f, 1.0f, zero, color, color, 0xFF00FFFF, 0xFF00FFFF);
    if (D_001B99C8[index] != 0)
        func_09ABD8(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
}
