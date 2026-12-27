/* RAC5 role
 * Symbol: func_0CD748
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A6C40 supplies both centers. A cubic curve sets D_001F392C, which
 *   func_0CD8C8 moves back.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0CE520
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001F281C;
extern float D_001F392C;
extern int D_001F2808;

extern int func_0ACCC8(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A6C40(struct Loc0CF1A0 *l);

void func_0CD748(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001F281C = D_001F281C + 0.72f;
    if (D_001F281C > 1.0f) {
        D_001F281C = 1.0f;
    }
    func_0ACCC8(0x2C4, &l1, 0.0f);
    func_0ACCC8(0x2C5, &l2, 0.0f);
    p = &D_001F392C;
    a = func_0A6C40(&l1);
    b = func_0A6C40(&l2);
    t = D_001F281C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001F281C == 1.0f) {
        D_001F2808 = 2;
    }
}
