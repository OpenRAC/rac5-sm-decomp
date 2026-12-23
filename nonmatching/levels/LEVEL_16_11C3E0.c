/* RAC5 role
 * Symbol: func_11C3E0
 * Name: DrawGaugeBar
 * Kind: descriptive
 * Subsystem: HUD / Gauge
 * Confidence: medium
 * Behavior: Draws the gauge selected by D_0019AEA0 when its alpha value is
 *   not zero: a border two units larger than the bar rectangle, a
 *   background in a modulated color, then a fill whose height is the
 *   current value divided by the maximum value of the gauge and whose color
 *   goes from 0xFF00FFFF to 0xFF0000FF with that ratio. When the marker
 *   flag of the gauge is set, it also draws icon 0x40 at the top of the
 *   fill.
 * Evidence: func_09ABA0 and func_09AC30 are the accepted flat and gradient
 *   rectangle calls, func_096E28 returns the height of the rectangle and
 *   D_002E1420 is divided by D_002E1428. Which gauge this is in the game is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11C3E0; 5 USA placements
 */

/* USA LEVEL_16.REL:0x11C3E0, 780 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 784 bytes; 26 differing words by position, 12 after alignment; first difference
 * +0x48. No matching credit.
 * Remaining difference: registers and order of the color mix. A clamp of the ratio whose
 * result nobody reads makes the body exact, but retail shows no instruction of it (blocker
 * 19); LEVEL_01:0x0D98E0 has such a test with a compare in retail.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_16:0x11C3E0 -- draws one gauge bar with a border, a background, a colored fill and an optional marker. */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0019AEA0;
extern unsigned int D_001B8528[];
extern int D_001B8538;
extern int D_001B853C;
extern int D_001B8540;
extern int D_001B8544;
extern unsigned char D_001B8548[];
extern float D_002E1420[];
extern float D_002E1428[];

extern void func_097540(unsigned int mode, float *offset);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern int func_096E28(int *range);
extern unsigned int func_196D18(float value);
extern void func_09AC30(short left, short top, short right, short bottom, float scaleX, float scaleY, float scaleZ,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3);
extern void func_09BBC8(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);

static inline unsigned int Modulate(unsigned int c, unsigned int a, unsigned int r, unsigned int g, unsigned int b)
{
    return ((((c >> 24) + 1) * a >> 8) << 24)
        | (((((c >> 16) & 0xFF) + 1) * r >> 8) << 16)
        | (((((c >> 8) & 0xFF) + 1) * g >> 8) << 8)
        | (((c & 0xFF) + 1) * b >> 8);
}

static inline float Mix(int from, int to, float t)
{
    return t * (to - from) + from;
}

void func_11C3E0(void)
{
    Rect r;
    int index = D_0019AEA0;
    unsigned int *alpha = &D_001B8528[index];
    unsigned int color;
    float ratio;
    float length;
    float zero;
    int height;

    if (*alpha == 0)
        return;
    func_097540(index, 0);
    zero = 0.0f;
    r.left = D_001B8538;
    r.right = D_001B853C;
    r.top = D_001B8540;
    r.bottom = D_001B8544;
    func_09ABA0(r.left - 2, r.top - 2, r.right + 2, r.bottom + 2, (*alpha & 0xFF) << 24);
    func_09ABA0(r.left, r.top, r.right, r.bottom, Modulate((*alpha << 24) | 0xFFFFFF, 0x80, 9, 0xA5, 0xD0));
    length = func_096E28(&r.left) - 4;
    ratio = D_002E1420[index] / D_002E1428[index];
    do {
        length *= ratio;
        color = func_196D18(Mix(255, 255, ratio)) << 24;
        color |= func_196D18(Mix(0, 0, ratio)) << 16;
        color |= func_196D18(Mix(255, 0, ratio)) << 8;
        color |= func_196D18(Mix(255, 255, ratio));
        height = (int)length + 2;
        func_09AC30(r.left + 1, r.bottom - height, r.right - 1, r.bottom - 2, 1.0f, 1.0f, zero, color, color, 0xFF00FFFF, 0xFF00FFFF);
    } while (0);
    if (D_001B8548[index] != 0)
        func_09BBC8(0x40, r.left + 10, r.bottom - height, 0x20, 0x20, 0xFFFFFFFF);
}
