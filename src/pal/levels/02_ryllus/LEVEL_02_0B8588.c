/* RAC5 role
 * Symbol: func_0B8588
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_00211160 for opacity and changes tint when
 *   D_0021116D reaches 13.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0B9218
 */
extern int D_00211154;
extern unsigned char D_0021116D;
extern int D_00211160;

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

void func_0B8588(void)
{
    int *p;
    int v;

    if (D_00211154 != 0) {
        D_00211154--;
    }
    WrapByte(&D_0021116D, 24);
    p = &D_00211160;
    if (D_00211154 == 0) {
        v = D_00211160 - 6;
    } else {
        v = D_00211160 + 6;
    }
    *p = v;
    ClampInt(&D_00211160, 255);
}
