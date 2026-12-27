/* RAC5 role
 * Symbol: func_0D05E0
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A9798 supplies both centers. A cubic curve sets D_0020D5AC, which
 *   func_0D0760 moves back.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D13C8
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_0020C49C;
extern float D_0020D5AC;
extern int D_0020C488;

extern int func_0AF820(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A9798(struct Loc0CF1A0 *l);

void func_0D05E0(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0020C49C = D_0020C49C + 0.72f;
    if (D_0020C49C > 1.0f) {
        D_0020C49C = 1.0f;
    }
    func_0AF820(0x2C4, &l1, 0.0f);
    func_0AF820(0x2C5, &l2, 0.0f);
    p = &D_0020D5AC;
    a = func_0A9798(&l1);
    b = func_0A9798(&l2);
    t = D_0020C49C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0020C49C == 1.0f) {
        D_0020C488 = 2;
    }
}
