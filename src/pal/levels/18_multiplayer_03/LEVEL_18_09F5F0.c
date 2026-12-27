/* RAC5 role
 * Symbol: func_09F5F0
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001AB660 for opacity and changes tint when
 *   D_001AB66D reaches 13.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A0230
 */
extern int D_001AB654;
extern unsigned char D_001AB66D;
extern int D_001AB660;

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

void func_09F5F0(void)
{
    int *p;
    int v;

    if (D_001AB654 != 0) {
        D_001AB654--;
    }
    WrapByte(&D_001AB66D, 24);
    p = &D_001AB660;
    if (D_001AB654 == 0) {
        v = D_001AB660 - 6;
    } else {
        v = D_001AB660 + 6;
    }
    *p = v;
    ClampInt(&D_001AB660, 255);
}
