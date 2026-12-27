/* RAC5 role
 * Symbol: func_0B3C78
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_002104A0 for opacity and changes tint when
 *   D_002104AD reaches 13.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B4908
 */
extern int D_00210494;
extern unsigned char D_002104AD;
extern int D_002104A0;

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

void func_0B3C78(void)
{
    int *p;
    int v;

    if (D_00210494 != 0) {
        D_00210494--;
    }
    WrapByte(&D_002104AD, 24);
    p = &D_002104A0;
    if (D_00210494 == 0) {
        v = D_002104A0 - 6;
    } else {
        v = D_002104A0 + 6;
    }
    *p = v;
    ClampInt(&D_002104A0, 255);
}
