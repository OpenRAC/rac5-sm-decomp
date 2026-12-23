/* RAC5 role
 * Symbol: func_11BD58
 * Name: DrawGaugeBar
 * Kind: descriptive
 * Subsystem: HUD / Gauge
 * Confidence: medium
 * Behavior: Draws the gauge selected by D_0018E4A0 when its alpha value is
 *   not zero: a border two units larger than the bar rectangle, a background
 *   in a modulated color, then a fill whose height is the current value
 *   divided by the maximum value of the gauge and whose color goes from
 *   0xFF00FFFF to 0xFF0000FF with that ratio. When the marker flag of the
 *   gauge is set, it also draws icon 0x40 at the top of the fill.
 * Evidence: func_09A098 and func_09A128 draw a flat and a shaded rectangle,
 *   func_096320 returns the height of the rectangle and D_002D2720 is divided
 *   by D_002D2728. Which gauge this is in the game is not known. One marked
 *   statement of the source is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11BD58; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11BD58 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0018E4A0;
extern unsigned int D_001ABB20[];
extern int D_001ABB30;
extern int D_001ABB34;
extern int D_001ABB38;
extern int D_001ABB3C;
extern unsigned char D_001ABB40[];
extern float D_002D2720[];
extern float D_002D2728[];

extern void func_096A38(unsigned int mode, float *offset);
extern void func_09A098(short x, short y, short right, short bottom, unsigned int color);
extern int func_096320(int *range);
extern unsigned int func_18A360(float value);
extern void func_09A128(short left, short top, short right, short bottom, float scaleX, float scaleY, float scaleZ,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09B0C0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);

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

void func_11BD58(void)
{
    Rect r;
    int index = D_0018E4A0;
    unsigned int *alpha = &D_001ABB20[index];
    unsigned int color;
    float ratio;
    float length;
    float zero;
    int height;

    if (*alpha == 0)
        return;
    func_096A38(index, 0);
    zero = 0.0f;
    r.left = D_001ABB30;
    r.right = D_001ABB34;
    r.top = D_001ABB38;
    r.bottom = D_001ABB3C;
    func_09A098(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (*alpha & 0xFF) << 24);
    func_09A098(r.left, r.top, r.right, r.bottom, Modulate((*alpha << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_096320(&r.left) - 4;
    ratio = D_002D2720[index] / D_002D2728[index];
    /* FAKEMATCH: limits the ratio and nobody reads the result. Registers and order in retail show a branch on this
     * value, compared with 0.0, that leaves no instruction. The upper limit and the wording are a guess; they are
     * those of LEVEL_16:0x11C880, where a part of the same check is still in retail. */
    Clamp01(ratio);
    length *= ratio;
    color = func_18A360(Mix(255, 255, ratio)) << 24;
    color |= func_18A360(Mix(0, 0, ratio)) << 16;
    color |= func_18A360(Mix(255, 0, ratio)) << 8;
    color |= func_18A360(Mix(255, 255, ratio));
    height = (int)length + 2;
    func_09A128(r.left + 1, r.bottom - height, r.right - 1, r.bottom - 2, 1.0f, 1.0f, zero, color, color, 0xFF00FFFF, 0xFF00FFFF);
    if (D_001ABB40[index] != 0)
        func_09B0C0(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
}
