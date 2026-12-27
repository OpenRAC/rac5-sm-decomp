/* RAC5 role
 * Symbol: func_0CF1A0
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A8680 supplies both centers. A cubic curve sets D_002045AC, which
 *   func_0CF320 moves back.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0CFF88
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_0020349C;
extern float D_002045AC;
extern int D_00203488;

extern int func_0AE708(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A8680(struct Loc0CF1A0 *l);

void func_0CF1A0(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0020349C = D_0020349C + 0.72f;
    if (D_0020349C > 1.0f) {
        D_0020349C = 1.0f;
    }
    func_0AE708(0x2C4, &l1, 0.0f);
    func_0AE708(0x2C5, &l2, 0.0f);
    p = &D_002045AC;
    a = func_0A8680(&l1);
    b = func_0A8680(&l2);
    t = D_0020349C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0020349C == 1.0f) {
        D_00203488 = 2;
    }
}
