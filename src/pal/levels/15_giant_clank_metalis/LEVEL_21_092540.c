/* RAC5 role
 * Symbol: func_092540
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_00150E20 for opacity and changes tint when
 *   D_00150E2D reaches 13.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x093138
 */
extern int D_00150E14;
extern unsigned char D_00150E2D;
extern int D_00150E20;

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

void func_092540(void)
{
    int *p;
    int v;

    if (D_00150E14 != 0) {
        D_00150E14--;
    }
    WrapByte(&D_00150E2D, 24);
    p = &D_00150E20;
    if (D_00150E14 == 0) {
        v = D_00150E20 - 6;
    } else {
        v = D_00150E20 + 6;
    }
    *p = v;
    ClampInt(&D_00150E20, 255);
}
