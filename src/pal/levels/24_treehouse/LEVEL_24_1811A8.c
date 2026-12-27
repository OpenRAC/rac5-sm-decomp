/* RAC5 role
 * Symbol: func_1811A8
 * Name: AdvanceShipAnimation
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: high
 * Behavior: Advances the selected segment by 1/25 second divided by its duration and
 *   applies the resulting pose. Returns one only when progress overshoots one and is
 *   clamped.
 * Evidence: func_17E938 drives the ship animation. Two state bytes select the four
 *   vectors and final parameter passed from D_001F2FE0 to func_181250.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1825C0
 */
extern char D_001F2FE0[];
extern void func_181250(char *o, char *p, char *q, char *r, char *s, float f);

int func_1811A8(char *o)
{
    int ret;
    unsigned int v;
    unsigned int a;
    char *base;
    char *p;
    float f;

    ret = 0;
    base = D_001F2FE0;
    v = *(unsigned char *)(o + 0x46);
    a = *(unsigned char *)(o + 0x45);
    p = base + v * 0x70 + a * 0x38;
    f = *(float *)(o + 0x70) + 1.0f / (*(float *)(p + 0x30) * 25.0f);
    *(float *)(o + 0x70) = f;
    if (f > 1.0f) {
        *(float *)(o + 0x70) = 1.0f;
        ret = 1;
    }
    func_181250(o, p, p + 0xC, p + 0x18, p + 0x24, *(float *)(p + 0x34));
    return ret;
}
