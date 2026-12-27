/* RAC5 role
 * Symbol: func_0AB4F0
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001CCE20 for opacity and changes tint when
 *   D_001CCE2D reaches 13.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AC120
 */
extern int D_001CCE14;
extern unsigned char D_001CCE2D;
extern int D_001CCE20;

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

void func_0AB4F0(void)
{
    int *p;
    int v;

    if (D_001CCE14 != 0) {
        D_001CCE14--;
    }
    WrapByte(&D_001CCE2D, 24);
    p = &D_001CCE20;
    if (D_001CCE14 == 0) {
        v = D_001CCE20 - 6;
    } else {
        v = D_001CCE20 + 6;
    }
    *p = v;
    ClampInt(&D_001CCE20, 255);
}
