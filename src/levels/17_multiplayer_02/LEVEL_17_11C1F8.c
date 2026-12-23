/* RAC5 role
 * Symbol: func_11C1F8
 * Name: DrawDoubleGauge
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer
 * Confidence: high
 * Behavior: Draws the two-part gauge of the selected slot when its opacity
 *   is not zero: a border and a tinted background, then two bars side by side
 *   whose height is current value over maximum and whose color is mixed
 *   between two table colors by that ratio, and an icon when the slot flag is
 *   set. Returns nothing.
 * Evidence: D_002D2730 is divided by D_002D2738 for each of two entries,
 *   func_18A360 converts the mixed channels to integers, func_09A128 draws
 *   each bar and func_09B0C0 the icon when D_001ABB40 is set for the slot.
 *   What the gauge stands for in the game mode is not established. The loop
 *   also limits the ratio to the range 0 to 1 without using the result; why is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11C1F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11C1F8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0018E4A0;
extern unsigned int D_001ABB44;
extern int D_001ABB30;
extern int D_001ABB34;
extern int D_001ABB38;
extern int D_001ABB3C;
extern unsigned char D_001ABB40[];
extern float D_002D2730[2];
extern float D_002D2738[2];
extern unsigned int D_001C31A8[2];
extern unsigned int D_001C31B0[2];

extern void func_096A38(unsigned int mode, float *offset);
extern void func_09A098(short x, short y, short right, short bottom, unsigned int color);
extern int func_096320(int *range);
extern int func_096268(int *range);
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

static inline float Min(float a, float b)
{
    return a < b ? a : b;
}

static inline float Mix(int from, int to, float t)
{
    return t * (to - from) + from;
}

static inline unsigned int MixColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color;

    color = func_18A360(Mix(from >> 24, to >> 24, t)) << 24;
    color |= func_18A360(Mix((from >> 16) & 0xFF, (to >> 16) & 0xFF, t)) << 16;
    color |= func_18A360(Mix((from >> 8) & 0xFF, (to >> 8) & 0xFF, t)) << 8;
    color |= func_18A360(Mix(from & 0xFF, to & 0xFF, t));
    return color;
}

void func_11C1F8(void)
{
    Rect r;
    int index;
    unsigned int color;
    float ratio;
    float length;
    float value;
    int left;
    int right;
    int width;
    int height;
    unsigned int i;

    if (D_001ABB44 == 0)
        return;
    index = D_0018E4A0;
    func_096A38(index, 0);
    r.left = D_001ABB30;
    r.right = D_001ABB34;
    r.top = D_001ABB38;
    r.bottom = D_001ABB3C;
    func_09A098(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (D_001ABB44 & 0xFF) << 24);
    func_09A098(r.left, r.top, r.right, r.bottom, Modulate((D_001ABB44 << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_096320(&r.left) - 4;
    width = (func_096268(&r.left) - 2) / 2;
    left = r.left;
    for (i = 0; i < 2; i++) {
        value = D_002D2730[i] / D_002D2738[i];
        ratio = value;
        /* Both limits are computed and not used: the bar takes the plain ratio. The game still loads the 0.0 of the test
         * before the division, inside the loop, and keeps the tested value and the used ratio in two registers. */
        Clamp01(ratio); /* FAKEMATCH: nobody reads the result of this limit; it only accounts for the 0.0 that retail loads before the division; without it the code is 20 bytes shorter */
        value = Min(ratio, 1.0f); /* FAKEMATCH: the result is set again before it is read; it only accounts for a second copy of the ratio; without it the code is 8 bytes shorter */
        right = left + width;
        color = MixColor(D_001C31B0[i], D_001C31A8[i], ratio);
        value = ratio * length;
        height = (int)value + 2;
        func_09A128(left + 1, r.bottom - height, right, r.bottom - 2, 1.0f, 1.0f, 0.0f, color, color, D_001C31B0[i], D_001C31B0[i]);
        left = right;
    }
    if (D_001ABB40[index] != 0) {
        height = (int)length + 2;
        func_09B0C0(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
    }
}
