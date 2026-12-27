/* RAC5 role
 * Symbol: func_0AEF28
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001E5FA0 for opacity and changes tint when
 *   D_001E5FAD reaches 13.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0AFBB8
 */
extern int D_001E5F94;
extern unsigned char D_001E5FAD;
extern int D_001E5FA0;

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

void func_0AEF28(void)
{
    int *p;
    int v;

    if (D_001E5F94 != 0) {
        D_001E5F94--;
    }
    WrapByte(&D_001E5FAD, 24);
    p = &D_001E5FA0;
    if (D_001E5F94 == 0) {
        v = D_001E5FA0 - 6;
    } else {
        v = D_001E5FA0 + 6;
    }
    *p = v;
    ClampInt(&D_001E5FA0, 255);
}
