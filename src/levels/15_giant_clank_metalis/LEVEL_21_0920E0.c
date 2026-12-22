/* RAC5 role
 * Symbol: func_0920E0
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
 * Evidence: func_08EFD0 gives the rectangle for id 0x2F, func_088FA8 its
 *   width, func_08CD78 draws and func_13FF70 rounds each color channel.
 *   D_00150E1C / D_00150E18 is the filled part, D_00150E20 the opacity and
 *   D_00150E2D the blink counter. What the gauge measures is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0920E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0920E0 */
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

extern float D_00150E18;
extern float D_00150E1C;
extern int D_00150E20;
extern float D_00150E24;
extern unsigned char D_00150E2C;
extern unsigned char D_00150E2D;

extern int func_08EFD0(unsigned int id, Rect *out, float v);
extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern int func_088FA8(Rect *r);
extern int func_13FF70(float v);
extern void func_089568(int value);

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
    return func_13FF70(t * (float)(to - from) + (float)from);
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
    func_08CD78(r->left_00, r->top_04, r->right_08, r->bottom_0C, color);
}

void func_0920E0(void)
{
    Rect rect;
    int width;
    unsigned int color;

    if (D_00150E20 == 0)
        return;
    func_08EFD0(0x2F, &rect, 0.0f);
    func_08CD78(rect.left_00 - 1, rect.top_04 - 1, rect.right_08 + 1, rect.bottom_0C + 1, WithAlpha(0, D_00150E20));
    if (D_00150E18 == D_00150E1C) {
        if (D_00150E2D < 13)
            FillRect(&rect, Tint((D_00150E20 << 24) | 0xFFFFFF, 0x8009A5D0));
        else
            FillRect(&rect, Tint((D_00150E20 << 24) | 0xFFFFFF, 0xB0AEE4FF));
    } else {
        FillRect(&rect, Tint((D_00150E20 << 24) | 0xFFFFFF, 0x8009A5D0));
    }
    width = (int)((float)(func_088FA8(&rect) - 4) * (D_00150E1C / D_00150E18)) + 2;
    color = D_00150E2C ? 0xFFFF7003 : 0xFF0370FF;
    func_08CD78(rect.left_00 + 2, rect.top_04 + 2, rect.left_00 + width, rect.bottom_0C - 2, MixColor(0xFF09A5D0, color, D_00150E24));
    func_089568(WithAlpha(0xFFFFFF, D_00150E20));
}
