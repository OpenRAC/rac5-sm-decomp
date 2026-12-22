/* RAC5 role
 * Symbol: func_0B2930
 * Name: DrawBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: low
 * Behavior: Draws a gauge in one HUD rectangle and does nothing while its
 *   opacity is 0. It draws a black border one pixel larger than the rectangle
 *   and then a tinted background; when the value equals its maximum the
 *   background changes to a second tint as long as the blink counter is 13 or
 *   more. The bar on top is as long as the value divided by the maximum, and
 *   its color moves from one color to one of two others with the blend factor.
 *   At the end the text color is set to white with the same opacity.
 * Evidence: func_0AF820 gives the rectangle for id 0x2F, func_0A97F8 its
 *   width, func_0AD5C8 draws and func_1F42D0 rounds each color channel.
 *   D_0020519C / D_00205198 is the filled part, D_002051A0 the opacity and
 *   D_002051AD the blink counter. What the gauge measures is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B2930; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B2930 */
typedef struct {
    unsigned short left_00;
    unsigned short pad_02;
    unsigned short top_04;
    unsigned short pad_06;
    unsigned short right_08;
    unsigned short pad_0A;
    unsigned short bottom_0C;
    unsigned short pad_0E;
} Rect;

extern float D_00205198;
extern float D_0020519C;
extern int D_002051A0;
extern float D_002051A4;
extern unsigned char D_002051AC;
extern unsigned char D_002051AD;

extern int func_0AF820(unsigned int id, Rect *out, float v);
extern void func_0AD5C8(short x, short y, short right, short bottom, unsigned int color);
extern int func_0A97F8(Rect *r);
extern int func_1F42D0(float v);
extern void func_0A9DB8(int value);

static __inline__ unsigned int WithAlpha(unsigned int rgb, unsigned char alpha)
{
    return (alpha << 24) | rgb;
}

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    return (((((color >> 24) + 1) * (tint >> 24)) >> 8) << 24)
        | (((((color >> 16 & 0xFF) + 1) * (tint >> 16 & 0xFF)) >> 8) << 16)
        | (((((color >> 8 & 0xFF) + 1) * (tint >> 8 & 0xFF)) >> 8) << 8)
        | (((color & 0xFF) + 1) * (tint & 0xFF)) >> 8;
}

static __inline__ int Mix(int from, int to, float t)
{
    return func_1F42D0(t * (float)(to - from) + (float)from);
}

static __inline__ unsigned int MixColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color;

    color = Mix(from >> 24, to >> 24, t) << 24;
    color |= Mix(from >> 16 & 0xFF, to >> 16 & 0xFF, t) << 16;
    color |= Mix(from >> 8 & 0xFF, to >> 8 & 0xFF, t) << 8;
    color |= Mix(from & 0xFF, to & 0xFF, t);
    return color;
}

static __inline__ void FillRect(const Rect *r, unsigned int color)
{
    func_0AD5C8(r->left_00, r->top_04, r->right_08, r->bottom_0C, color);
}

void func_0B2930(void)
{
    Rect rect;
    int width;
    unsigned int color;

    if (D_002051A0 == 0)
        return;
    func_0AF820(0x2F, &rect, 0.0f);
    func_0AD5C8(rect.left_00 - 1, rect.top_04 - 1, rect.right_08 + 1, rect.bottom_0C + 1, WithAlpha(0, D_002051A0));
    if (D_00205198 == D_0020519C) {
        if (D_002051AD < 13)
            FillRect(&rect, Tint((D_002051A0 << 24) | 0xFFFFFF, 0x8009A5D0));
        else
            FillRect(&rect, Tint((D_002051A0 << 24) | 0xFFFFFF, 0xB0AEE4FF));
    } else {
        FillRect(&rect, Tint((D_002051A0 << 24) | 0xFFFFFF, 0x8009A5D0));
    }
    width = (int)((float)(func_0A97F8(&rect) - 4) * (D_0020519C / D_00205198)) + 2;
    color = D_002051AC ? 0xFFFF7003 : 0xFF0370FF;
    func_0AD5C8(rect.left_00 + 2, rect.top_04 + 2, rect.left_00 + width, rect.bottom_0C - 2, MixColor(0xFF09A5D0, color, D_002051A4));
    func_0A9DB8(WithAlpha(0xFFFFFF, D_002051A0));
}
