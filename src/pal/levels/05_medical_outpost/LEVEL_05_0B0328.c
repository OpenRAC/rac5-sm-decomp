/* RAC5 role
 * Symbol: func_0B0328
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
 * Evidence: func_0ACCC8 gives the rectangles 0x31 and 0x32, func_0A6CA0 the
 *   width, func_0AAA70 draws and func_12DE28 returns the text of an id.
 *   LEVEL_01:0x0B2298 sets the message id, the maximum and the value. That the
 *   gauge shows the state of a named opponent is inferred from the label.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B0FA8
 */

/* LEVEL_05.REL:0x0B0FA8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_001EB538;
extern int D_001EB53C;
extern float D_001EB540;
extern float D_001EB544;
extern float D_001EB548;
extern float D_001EB54C;
extern int D_001EB550;
extern char D_001EB558[];
extern unsigned char D_001EB5D8;
extern float D_001EB5DC;
extern float D_001EB5E0;

extern int func_0ACCC8(unsigned int id, Rect *out, float value);
extern void func_0AAA70(short left, short top, short right, short bottom, unsigned int color);
extern int func_0A6CA0(Rect *rect);
extern void func_0A7260(int color);
extern void func_0A7E80(short x, short y, char *text);
extern char *func_12DE28(int id);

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
    func_0AAA70(rect->left, rect->top, rect->right, rect->bottom, color);
}

void func_0B0328(void)
{
    Rect rect;
    float goal;
    float step;
    int width;

    if (D_001EB550 == 0) {
        return;
    }
    func_0ACCC8(0x31, &rect, 0.0f);
    func_0AAA70(rect.left - 1, rect.top - 1, rect.right + 1, rect.bottom + 1, WithAlpha(0, D_001EB550));
    FillRect(&rect, Tint((D_001EB550 << 24) | 0xFFFFFF, 0x8009A5D0));
    goal = func_0A6CA0(&rect) - 4;
    goal *= D_001EB544 / D_001EB540;
    step = Clamp(goal - D_001EB5DC, -(10.0f * STEP), (10.0f * STEP));
    D_001EB5DC += step;
    width = (int)D_001EB5DC + 2;
    func_0AAA70(rect.left + 2, rect.top + 2, rect.left + width, rect.bottom - 2, Tint((D_001EB550 << 24) | 0xFFFFFF, 0xFF09A5D0));
    if (D_001EB538 != 0) {
        goal = func_0A6CA0(&rect);
        goal *= D_001EB54C / D_001EB548;
        step = Clamp(goal - D_001EB5E0, -(10.0f * STEP), (10.0f * STEP));
        D_001EB5E0 += step;
        func_0ACCC8(0x31, &rect, 0.0f);
        func_0AAA70(rect.left, rect.top, (int)(rect.left + D_001EB5E0), rect.bottom, Tint((D_001EB550 << 24) | 0xFFFFFF, 0x4000FF00));
    }
    func_0ACCC8(0x32, &rect, 0.0f);
    func_0A7260(WithAlpha(0xFFFFFF, D_001EB550));
    if (D_001EB5D8) {
        func_0A7E80(rect.left, rect.bottom, D_001EB558);
    } else {
        func_0A7E80(rect.left, rect.bottom, func_12DE28(D_001EB53C));
    }
}
