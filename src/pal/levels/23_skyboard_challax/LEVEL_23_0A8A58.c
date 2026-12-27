/* RAC5 role
 * Symbol: func_0A8A58
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001CF5A0 for opacity and changes tint when
 *   D_001CF5AD reaches 13.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0A9678
 */
extern int D_001CF594;
extern unsigned char D_001CF5AD;
extern int D_001CF5A0;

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

void func_0A8A58(void)
{
    int *p;
    int v;

    if (D_001CF594 != 0) {
        D_001CF594--;
    }
    WrapByte(&D_001CF5AD, 24);
    p = &D_001CF5A0;
    if (D_001CF594 == 0) {
        v = D_001CF5A0 - 6;
    } else {
        v = D_001CF5A0 + 6;
    }
    *p = v;
    ClampInt(&D_001CF5A0, 255);
}
