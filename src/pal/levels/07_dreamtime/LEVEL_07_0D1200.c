/* RAC5 role
 * Symbol: func_0D1200
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0AA680 supplies both centers. A cubic curve sets D_002188AC, which
 *   func_0D1380 moves back.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D1FE8
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_0021779C;
extern float D_002188AC;
extern int D_00217788;

extern int func_0B0708(int id, struct Loc0CF1A0 *out, float f);
extern int func_0AA680(struct Loc0CF1A0 *l);

void func_0D1200(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0021779C = D_0021779C + 0.72f;
    if (D_0021779C > 1.0f) {
        D_0021779C = 1.0f;
    }
    func_0B0708(0x2C4, &l1, 0.0f);
    func_0B0708(0x2C5, &l2, 0.0f);
    p = &D_002188AC;
    a = func_0AA680(&l1);
    b = func_0AA680(&l2);
    t = D_0021779C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0021779C == 1.0f) {
        D_00217788 = 2;
    }
}
