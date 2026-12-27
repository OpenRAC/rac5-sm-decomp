/* RAC5 role
 * Symbol: func_0CEF88
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A8400 supplies both centers. A cubic curve sets D_0021CC2C, which
 *   func_0CF108 moves back.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CFD70
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_0021BB1C;
extern float D_0021CC2C;
extern int D_0021BB08;

extern int func_0AE488(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A8400(struct Loc0CF1A0 *l);

void func_0CEF88(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0021BB1C = D_0021BB1C + 0.72f;
    if (D_0021BB1C > 1.0f) {
        D_0021BB1C = 1.0f;
    }
    func_0AE488(0x2C4, &l1, 0.0f);
    func_0AE488(0x2C5, &l2, 0.0f);
    p = &D_0021CC2C;
    a = func_0A8400(&l1);
    b = func_0A8400(&l2);
    t = D_0021BB1C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0021BB1C == 1.0f) {
        D_0021BB08 = 2;
    }
}
