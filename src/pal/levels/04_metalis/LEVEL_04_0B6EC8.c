/* RAC5 role
 * Symbol: func_0B6EC8
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_00215660 for opacity and changes tint when
 *   D_0021566D reaches 13.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0B7B58
 */
extern int D_00215654;
extern unsigned char D_0021566D;
extern int D_00215660;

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

void func_0B6EC8(void)
{
    int *p;
    int v;

    if (D_00215654 != 0) {
        D_00215654--;
    }
    WrapByte(&D_0021566D, 24);
    p = &D_00215660;
    if (D_00215654 == 0) {
        v = D_00215660 - 6;
    } else {
        v = D_00215660 + 6;
    }
    *p = v;
    ClampInt(&D_00215660, 255);
}
