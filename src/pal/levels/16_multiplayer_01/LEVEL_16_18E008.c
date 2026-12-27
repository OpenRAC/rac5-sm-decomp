/* RAC5 role
 * Symbol: func_18E008
 * Name: ScaleEffectOpacity
 * Kind: inferred
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Converts the upper byte of the packed color to a rate over about five
 *   frames and submits the effect with the original color.
 * Evidence: The caller supplies color 0xFFFF8080. The divisor also goes to func_0CC968
 *   as a separate argument, suggesting a lifetime.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x18F3B0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001BE6C8;
extern char D_001CCD28[];
extern void func_0CC968(float f12, float pitch, int a0, int a1, int a2, void *pos, int t0, float f14, float f15, float f16);

void func_18E008(int *p)
{
    unsigned int w;
    int hi;
    float fv;

    w = (unsigned int)p[1];
    hi = (int)(w >> 24);
    if (hi >= 0) {
        fv = (float)hi;
    } else {
        fv = (float)((hi & 1) | (int)(w >> 25));
        fv = fv + fv;
    }
    fv = fv / (6.000119209289551f / STEP);
    func_0CC968(0.20000000298023224f, (0.10000000894069672f * STEP), D_001BE6C8, p[1], p[0], D_001CCD28, 0, (6.000119209289551f / STEP), fv, 0.18f);
}
