/* RAC5 role
 * Symbol: func_09FBC8
 * Name: DrawTargetGauge
 * Kind: inferred
 * Subsystem: HUD
 * Confidence: medium
 * Behavior: Draws a gauge with a label in two HUD rectangles and does
 *   nothing while its opacity is 0. It draws a dark border, a tinted
 *   background and a bar whose length moves toward the value divided by the
 *   maximum by at most 10 pixels per frame. When a second value is active, a
 *   half transparent green bar is drawn over it in the same way. Last it sets
 *   the text color to white with the same opacity and prints either a prepared
 *   text or the text of a message id.
 * Evidence: func_09C2F0 gives the rectangles 0x31 and 0x32, func_096268 the
 *   width, func_09A098 draws and func_10E8A8 returns the text of an id.
 *   LEVEL_01:0x0B2298 sets the message id, the maximum and the value. That the
 *   gauge shows the state of a named opponent is inferred from the label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A0808
 */

/* LEVEL_17.REL:0x0A0808 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0019D7F8;
extern int D_0019D7FC;
extern float D_0019D800;
extern float D_0019D804;
extern float D_0019D808;
extern float D_0019D80C;
extern int D_0019D810;
extern char D_0019D818[];
extern unsigned char D_0019D898;
extern float D_0019D89C;
extern float D_0019D8A0;

extern int func_09C2F0(unsigned int id, Rect *out, float value);
extern void func_09A098(short left, short top, short right, short bottom, unsigned int color);
extern int func_096268(Rect *rect);
extern void func_096858(int color);
extern void func_0974A8(short x, short y, char *text);
extern char *func_10E8A8(int id);

static __inline__ unsigned int WithAlpha(unsigned int rgb, unsigned char alpha)
{
    return (alpha << 24) | rgb;
}

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    unsigned int blue = color & 0xFF;
    unsigned int green = color >> 8 & 0xFF;
    unsigned int alpha = color >> 24;
    unsigned int red = color >> 16 & 0xFF;

    return ((((alpha + 1) * (tint >> 24)) >> 8) << 24)
        | ((((red + 1) * (tint >> 16 & 0xFF)) >> 8) << 16)
        | ((((green + 1) * (tint >> 8 & 0xFF)) >> 8) << 8)
        | (((blue + 1) * (tint & 0xFF)) >> 8);
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ void FillRect(const Rect *rect, unsigned int color)
{
    func_09A098(rect->left, rect->top, rect->right, rect->bottom, color);
}

void func_09FBC8(void)
{
    Rect rect;
    float goal;
    float step;
    int width;

    if (D_0019D810 == 0) {
        return;
    }
    func_09C2F0(0x31, &rect, 0.0f);
    func_09A098(rect.left - 1, rect.top - 1, rect.right + 1, rect.bottom + 1, WithAlpha(0, D_0019D810));
    FillRect(&rect, Tint((D_0019D810 << 24) | 0xFFFFFF, 0x8009A5D0));
    goal = func_096268(&rect) - 4;
    goal *= D_0019D804 / D_0019D800;
    step = Clamp(goal - D_0019D89C, -(10.0f * STEP), (10.0f * STEP));
    D_0019D89C += step;
    width = (int)D_0019D89C + 2;
    func_09A098(rect.left + 2, rect.top + 2, rect.left + width, rect.bottom - 2, Tint((D_0019D810 << 24) | 0xFFFFFF, 0xFF09A5D0));
    if (D_0019D7F8 != 0) {
        goal = func_096268(&rect);
        goal *= D_0019D80C / D_0019D808;
        step = Clamp(goal - D_0019D8A0, -(10.0f * STEP), (10.0f * STEP));
        D_0019D8A0 += step;
        func_09C2F0(0x31, &rect, 0.0f);
        func_09A098(rect.left, rect.top, (int)(rect.left + D_0019D8A0), rect.bottom, Tint((D_0019D810 << 24) | 0xFFFFFF, 0x4000FF00));
    }
    func_09C2F0(0x32, &rect, 0.0f);
    func_096858(WithAlpha(0xFFFFFF, D_0019D810));
    if (D_0019D898) {
        func_0974A8(rect.left, rect.bottom, D_0019D818);
    } else {
        func_0974A8(rect.left, rect.bottom, func_10E8A8(D_0019D7FC));
    }
}
