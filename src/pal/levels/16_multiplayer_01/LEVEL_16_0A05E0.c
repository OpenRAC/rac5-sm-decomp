/* RAC5 role
 * Symbol: func_0A05E0
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001AA1E0 for opacity and changes tint when
 *   D_001AA1ED reaches 13.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A1220
 */
extern int D_001AA1D4;
extern unsigned char D_001AA1ED;
extern int D_001AA1E0;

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

void func_0A05E0(void)
{
    int *p;
    int v;

    if (D_001AA1D4 != 0) {
        D_001AA1D4--;
    }
    WrapByte(&D_001AA1ED, 24);
    p = &D_001AA1E0;
    if (D_001AA1D4 == 0) {
        v = D_001AA1E0 - 6;
    } else {
        v = D_001AA1E0 + 6;
    }
    *p = v;
    ClampInt(&D_001AA1E0, 255);
}
