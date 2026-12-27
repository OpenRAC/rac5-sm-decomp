/* RAC5 role
 * Symbol: func_0BC5B0
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_00245060 for opacity and changes tint when
 *   D_0024506D reaches 13.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0BD240
 */
extern int D_00245054;
extern unsigned char D_0024506D;
extern int D_00245060;

static inline void WrapByte(unsigned char *p, unsigned int limit)
{
    *p = *p + 1;
    if (*p > limit) {
        *p = 0;
    }
}

static inline void ClampInt(int *p, int max)
{
    if (*p > max) {
        *p = max;
    }
    if (*p < 0) {
        *p = 0;
    }
}

void func_0BC5B0(void)
{
    int *p;
    int v;

    if (D_00245054 != 0) {
        D_00245054--;
    }
    WrapByte(&D_0024506D, 24);
    p = &D_00245060;
    if (D_00245054 == 0) {
        v = D_00245060 - 6;
    } else {
        v = D_00245060 + 6;
    }
    *p = v;
    ClampInt(&D_00245060, 255);
}
