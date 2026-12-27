/* RAC5 role
 * Symbol: func_08ACD8
 * Name: UpdateBlinkingGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Advance the blink counter modulo 25 and count down the display timer. Fade in
 *   or out by six opacity units per update and clamp to the byte range.
 * Evidence: DrawBlinkingGauge uses D_0010C8C0 for opacity and changes tint when
 *   D_0010C8CD reaches 13.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08B8A8
 */
extern int D_0010C8B4;
extern unsigned char D_0010C8CD;
extern int D_0010C8C0;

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

void func_08ACD8(void)
{
    int *p;
    int v;

    if (D_0010C8B4 != 0) {
        D_0010C8B4--;
    }
    WrapByte(&D_0010C8CD, 24);
    p = &D_0010C8C0;
    if (D_0010C8B4 == 0) {
        v = D_0010C8C0 - 6;
    } else {
        v = D_0010C8C0 + 6;
    }
    *p = v;
    ClampInt(&D_0010C8C0, 255);
}
