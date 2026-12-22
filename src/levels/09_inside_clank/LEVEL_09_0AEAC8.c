/* RAC5 role
 * Symbol: func_0AEAC8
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
 * Evidence: func_0AB9B8 gives the rectangle for id 0x2F, func_0A5990 its
 *   width, func_0A9760 draws and func_1D50E0 rounds each color channel.
 *   D_001E5F9C / D_001E5F98 is the filled part, D_001E5FA0 the opacity and
 *   D_001E5FAD the blink counter. What the gauge measures is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0AEAC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0AEAC8 */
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

extern float D_001E5F98;
extern float D_001E5F9C;
extern int D_001E5FA0;
extern float D_001E5FA4;
extern unsigned char D_001E5FAC;
extern unsigned char D_001E5FAD;

extern int func_0AB9B8(unsigned int id, Rect *out, float v);
extern void func_0A9760(short x, short y, short right, short bottom, unsigned int color);
extern int func_0A5990(Rect *r);
extern int func_1D50E0(float v);
extern void func_0A5F50(int value);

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
    return func_1D50E0(t * (float)(to - from) + (float)from);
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
    func_0A9760(r->left_00, r->top_04, r->right_08, r->bottom_0C, color);
}

void func_0AEAC8(void)
{
    Rect rect;
    int width;
    unsigned int color;

    if (D_001E5FA0 == 0)
        return;
    func_0AB9B8(0x2F, &rect, 0.0f);
    func_0A9760(rect.left_00 - 1, rect.top_04 - 1, rect.right_08 + 1, rect.bottom_0C + 1, WithAlpha(0, D_001E5FA0));
    if (D_001E5F98 == D_001E5F9C) {
        if (D_001E5FAD < 13)
            FillRect(&rect, Tint((D_001E5FA0 << 24) | 0xFFFFFF, 0x8009A5D0));
        else
            FillRect(&rect, Tint((D_001E5FA0 << 24) | 0xFFFFFF, 0xB0AEE4FF));
    } else {
        FillRect(&rect, Tint((D_001E5FA0 << 24) | 0xFFFFFF, 0x8009A5D0));
    }
    width = (int)((float)(func_0A5990(&rect) - 4) * (D_001E5F9C / D_001E5F98)) + 2;
    color = D_001E5FAC ? 0xFFFF7003 : 0xFF0370FF;
    func_0A9760(rect.left_00 + 2, rect.top_04 + 2, rect.left_00 + width, rect.bottom_0C - 2, MixColor(0xFF09A5D0, color, D_001E5FA4));
    func_0A5F50(WithAlpha(0xFFFFFF, D_001E5FA0));
}
