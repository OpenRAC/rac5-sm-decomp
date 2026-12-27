/* RAC5 role
 * Symbol: func_0B1A60
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_00214820 for opacity and changes tint when
 *   D_0021482D reaches 13.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B26F0
 */
extern int D_00214814;
extern unsigned char D_0021482D;
extern int D_00214820;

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

void func_0B1A60(void)
{
    int *p;
    int v;

    if (D_00214814 != 0) {
        D_00214814--;
    }
    WrapByte(&D_0021482D, 24);
    p = &D_00214820;
    if (D_00214814 == 0) {
        v = D_00214820 - 6;
    } else {
        v = D_00214820 + 6;
    }
    *p = v;
    ClampInt(&D_00214820, 255);
}
