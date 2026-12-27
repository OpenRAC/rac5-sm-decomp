/* RAC5 role
 * Symbol: func_09FAD8
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_0019D7E0 for opacity and changes tint when
 *   D_0019D7ED reaches 13.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A0718
 */
extern int D_0019D7D4;
extern unsigned char D_0019D7ED;
extern int D_0019D7E0;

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

void func_09FAD8(void)
{
    int *p;
    int v;

    if (D_0019D7D4 != 0) {
        D_0019D7D4--;
    }
    WrapByte(&D_0019D7ED, 24);
    p = &D_0019D7E0;
    if (D_0019D7D4 == 0) {
        v = D_0019D7E0 - 6;
    } else {
        v = D_0019D7E0 + 6;
    }
    *p = v;
    ClampInt(&D_0019D7E0, 255);
}
