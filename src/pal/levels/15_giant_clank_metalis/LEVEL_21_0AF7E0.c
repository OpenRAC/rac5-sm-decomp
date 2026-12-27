/* RAC5 role
 * Symbol: func_0AF7E0
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_088F48 supplies both centers. A cubic curve sets D_0015922C, which
 *   func_0AF960 moves back.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B0518
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_0015811C;
extern float D_0015922C;
extern int D_00158108;

extern int func_08EFD0(int id, struct Loc0CF1A0 *out, float f);
extern int func_088F48(struct Loc0CF1A0 *l);

void func_0AF7E0(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0015811C = D_0015811C + 0.72f;
    if (D_0015811C > 1.0f) {
        D_0015811C = 1.0f;
    }
    func_08EFD0(0x2C4, &l1, 0.0f);
    func_08EFD0(0x2C5, &l2, 0.0f);
    p = &D_0015922C;
    a = func_088F48(&l1);
    b = func_088F48(&l2);
    t = D_0015811C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0015811C == 1.0f) {
        D_00158108 = 2;
    }
}
