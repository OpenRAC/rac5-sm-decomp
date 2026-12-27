/* RAC5 role
 * Symbol: func_0A8DC8
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_081408 supplies both centers. A cubic curve sets D_00114B3C, which
 *   func_0A8F48 moves back.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A9AB0
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_00113A2C;
extern float D_00114B3C;
extern int D_00113A18;

extern int func_0874F0(int id, struct Loc0CF1A0 *out, float f);
extern int func_081408(struct Loc0CF1A0 *l);

void func_0A8DC8(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_00113A2C = D_00113A2C + 0.72f;
    if (D_00113A2C > 1.0f) {
        D_00113A2C = 1.0f;
    }
    func_0874F0(0x2C4, &l1, 0.0f);
    func_0874F0(0x2C5, &l2, 0.0f);
    p = &D_00114B3C;
    a = func_081408(&l1);
    b = func_081408(&l2);
    t = D_00113A2C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_00113A2C == 1.0f) {
        D_00113A18 = 2;
    }
}
