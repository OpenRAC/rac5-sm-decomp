/* RAC5 role
 * Symbol: func_0B0238
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_001EB520 for opacity and changes tint when
 *   D_001EB52D reaches 13.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B0EB8
 */
extern int D_001EB514;
extern unsigned char D_001EB52D;
extern int D_001EB520;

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

void func_0B0238(void)
{
    int *p;
    int v;

    if (D_001EB514 != 0) {
        D_001EB514--;
    }
    WrapByte(&D_001EB52D, 24);
    p = &D_001EB520;
    if (D_001EB514 == 0) {
        v = D_001EB520 - 6;
    } else {
        v = D_001EB520 + 6;
    }
    *p = v;
    ClampInt(&D_001EB520, 255);
}
