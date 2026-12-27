/* RAC5 role
 * Symbol: func_0BE898
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_096D10 supplies both centers. A cubic curve sets D_001B245C, which
 *   func_0BEA18 moves back.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0BF5F0
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001B134C;
extern float D_001B245C;
extern int D_001B1338;

extern int func_09CDF8(int id, struct Loc0CF1A0 *out, float f);
extern int func_096D10(struct Loc0CF1A0 *l);

void func_0BE898(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001B134C = D_001B134C + 0.72f;
    if (D_001B134C > 1.0f) {
        D_001B134C = 1.0f;
    }
    func_09CDF8(0x2C4, &l1, 0.0f);
    func_09CDF8(0x2C5, &l2, 0.0f);
    p = &D_001B245C;
    a = func_096D10(&l1);
    b = func_096D10(&l2);
    t = D_001B134C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001B134C == 1.0f) {
        D_001B1338 = 2;
    }
}
