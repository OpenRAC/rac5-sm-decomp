/* RAC5 role
 * Symbol: func_0C9AA0
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A2E50 supplies both centers. A cubic curve sets D_001F34AC, which
 *   func_0C9C20 moves back.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0CA878
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001F239C;
extern float D_001F34AC;
extern int D_001F2388;

extern int func_0A8ED8(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A2E50(struct Loc0CF1A0 *l);

void func_0C9AA0(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001F239C = D_001F239C + 0.72f;
    if (D_001F239C > 1.0f) {
        D_001F239C = 1.0f;
    }
    func_0A8ED8(0x2C4, &l1, 0.0f);
    func_0A8ED8(0x2C5, &l2, 0.0f);
    p = &D_001F34AC;
    a = func_0A2E50(&l1);
    b = func_0A2E50(&l2);
    t = D_001F239C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001F239C == 1.0f) {
        D_001F2388 = 2;
    }
}
