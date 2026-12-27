/* RAC5 role
 * Symbol: func_0AF018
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
 * Evidence: func_0AB9B8 gives the rectangles 0x31 and 0x32, func_0A5990 the
 *   width, func_0A9760 draws and func_12B448 returns the text of an id.
 *   LEVEL_01:0x0B2298 sets the message id, the maximum and the value. That the
 *   gauge shows the state of a named opponent is inferred from the label.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0AFCA8
 */

/* LEVEL_09.REL:0x0AFCA8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_001E5FB8;
extern int D_001E5FBC;
extern float D_001E5FC0;
extern float D_001E5FC4;
extern float D_001E5FC8;
extern float D_001E5FCC;
extern int D_001E5FD0;
extern char D_001E5FD8[];
extern unsigned char D_001E6058;
extern float D_001E605C;
extern float D_001E6060;

extern int func_0AB9B8(unsigned int id, Rect *out, float value);
extern void func_0A9760(short left, short top, short right, short bottom, unsigned int color);
extern int func_0A5990(Rect *rect);
extern void func_0A5F50(int color);
extern void func_0A6B70(short x, short y, char *text);
extern char *func_12B448(int id);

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
    func_0A9760(rect->left, rect->top, rect->right, rect->bottom, color);
}

void func_0AF018(void)
{
    Rect rect;
    float goal;
    float step;
    int width;

    if (D_001E5FD0 == 0) {
        return;
    }
    func_0AB9B8(0x31, &rect, 0.0f);
    func_0A9760(rect.left - 1, rect.top - 1, rect.right + 1, rect.bottom + 1, WithAlpha(0, D_001E5FD0));
    FillRect(&rect, Tint((D_001E5FD0 << 24) | 0xFFFFFF, 0x8009A5D0));
    goal = func_0A5990(&rect) - 4;
    goal *= D_001E5FC4 / D_001E5FC0;
    step = Clamp(goal - D_001E605C, -(10.0f * STEP), (10.0f * STEP));
    D_001E605C += step;
    width = (int)D_001E605C + 2;
    func_0A9760(rect.left + 2, rect.top + 2, rect.left + width, rect.bottom - 2, Tint((D_001E5FD0 << 24) | 0xFFFFFF, 0xFF09A5D0));
    if (D_001E5FB8 != 0) {
        goal = func_0A5990(&rect);
        goal *= D_001E5FCC / D_001E5FC8;
        step = Clamp(goal - D_001E6060, -(10.0f * STEP), (10.0f * STEP));
        D_001E6060 += step;
        func_0AB9B8(0x31, &rect, 0.0f);
        func_0A9760(rect.left, rect.top, (int)(rect.left + D_001E6060), rect.bottom, Tint((D_001E5FD0 << 24) | 0xFFFFFF, 0x4000FF00));
    }
    func_0AB9B8(0x32, &rect, 0.0f);
    func_0A5F50(WithAlpha(0xFFFFFF, D_001E5FD0));
    if (D_001E6058) {
        func_0A6B70(rect.left, rect.bottom, D_001E5FD8);
    } else {
        func_0A6B70(rect.left, rect.bottom, func_12B448(D_001E5FBC));
    }
}
