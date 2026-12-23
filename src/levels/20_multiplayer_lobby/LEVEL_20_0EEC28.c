/* RAC5 role
 * Symbol: func_0EEC28
 * Name: DrawDoubleGauge
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer
 * Confidence: high
 * Behavior: Draws the two-part gauge of the selected slot when its opacity
 *   is not zero: a border and a tinted background, then two bars side by side
 *   whose height is current value over maximum and whose color is mixed
 *   between two table colors by that ratio, and an icon when the slot flag is
 *   set. Returns nothing.
 * Evidence: D_00204988 is divided by D_00204990 for each of two entries,
 *   func_0F9448 converts the mixed channels to integers, func_085328 draws
 *   each bar and func_0862C0 the icon when D_0011ABE8 is set for the slot.
 *   What the gauge stands for in the game mode is not established. The loop
 *   also limits the ratio to the range 0 to 1 without using the result; why is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0EEC28; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0EEC28 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_000FD588;
extern unsigned int D_0011ABEC;
extern int D_0011ABD8;
extern int D_0011ABDC;
extern int D_0011ABE0;
extern int D_0011ABE4;
extern unsigned char D_0011ABE8[];
extern float D_00204988[2];
extern float D_00204990[2];
extern unsigned int D_00130D98[2];
extern unsigned int D_00130DA0[2];

extern void func_081C38(unsigned int mode, float *offset);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern int func_081520(int *range);
extern int func_081468(int *range);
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

    color = func_0F9448(Mix(from >> 24, to >> 24, t)) << 24;
    color |= func_0F9448(Mix((from >> 16) & 0xFF, (to >> 16) & 0xFF, t)) << 16;
    color |= func_0F9448(Mix((from >> 8) & 0xFF, (to >> 8) & 0xFF, t)) << 8;
    color |= func_0F9448(Mix(from & 0xFF, to & 0xFF, t));
    return color;
}

void func_0EEC28(void)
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

    if (D_0011ABEC == 0)
        return;
    index = D_000FD588;
    func_081C38(index, 0);
    r.left = D_0011ABD8;
    r.right = D_0011ABDC;
    r.top = D_0011ABE0;
    r.bottom = D_0011ABE4;
    func_085298(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (D_0011ABEC & 0xFF) << 24);
    func_085298(r.left, r.top, r.right, r.bottom, Modulate((D_0011ABEC << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_081520(&r.left) - 4;
    width = (func_081468(&r.left) - 2) / 2;
    left = r.left;
    for (i = 0; i < 2; i++) {
        value = D_00204988[i] / D_00204990[i];
        ratio = value;
        /* Both limits are computed and not used: the bar takes the plain ratio. The game still loads the 0.0 of the test
         * before the division, inside the loop, and keeps the tested value and the used ratio in two registers. */
        Clamp01(ratio); /* FAKEMATCH: nobody reads the result of this limit; it only accounts for the 0.0 that retail loads before the division; without it the code is 20 bytes shorter */
        value = Min(ratio, 1.0f); /* FAKEMATCH: the result is set again before it is read; it only accounts for a second copy of the ratio; without it the code is 8 bytes shorter */
        right = left + width;
        color = MixColor(D_00130DA0[i], D_00130D98[i], ratio);
        value = ratio * length;
        height = (int)value + 2;
        func_085328(left + 1, r.bottom - height, right, r.bottom - 2, 1.0f, 1.0f, 0.0f, color, color, D_00130DA0[i], D_00130DA0[i]);
        left = right;
    }
    if (D_0011ABE8[index] != 0) {
        height = (int)length + 2;
        func_0862C0(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
    }
}
