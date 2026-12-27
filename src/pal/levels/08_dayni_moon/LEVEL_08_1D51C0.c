/* RAC5 role
 * Symbol: func_1D51C0
 * Name: AdvanceShipAnimation
 * Kind: descriptive
 * Subsystem: Animation
 * Confidence: high
 * Behavior: Advances the selected segment by 1/25 second divided by its duration and
 *   applies the resulting pose. Returns one only when progress overshoots one and is
 *   clamped.
 * Evidence: func_1D2950 drives the ship animation. Two state bytes select the four
 *   vectors and final parameter passed from D_002736C0 to func_1D5268.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1D66C8
 */
extern char D_002736C0[];
extern void func_1D5268(char *o, char *p, char *q, char *r, char *s, float f);

int func_1D51C0(char *o)
{
    int ret;
    unsigned int v;
    unsigned int a;
    char *base;
    char *p;
    float f;

    ret = 0;
    base = D_002736C0;
    v = *(unsigned char *)(o + 0x46);
    a = *(unsigned char *)(o + 0x45);
    p = base + v * 0x70 + a * 0x38;
    f = *(float *)(o + 0x70) + 1.0f / (*(float *)(p + 0x30) * 25.0f);
    *(float *)(o + 0x70) = f;
    if (f > 1.0f) {
        *(float *)(o + 0x70) = 1.0f;
        ret = 1;
    }
    func_1D5268(o, p, p + 0xC, p + 0x18, p + 0x24, *(float *)(p + 0x34));
    return ret;
}
