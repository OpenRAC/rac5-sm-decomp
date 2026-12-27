/* RAC5 role
 * Symbol: func_0BE170
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0965A0 supplies both centers. A cubic curve sets D_001B35DC, which
 *   func_0BE2F0 moves back.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BEEC8
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001B24CC;
extern float D_001B35DC;
extern int D_001B24B8;

extern int func_09C688(int id, struct Loc0CF1A0 *out, float f);
extern int func_0965A0(struct Loc0CF1A0 *l);

void func_0BE170(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001B24CC = D_001B24CC + 0.72f;
    if (D_001B24CC > 1.0f) {
        D_001B24CC = 1.0f;
    }
    func_09C688(0x2C4, &l1, 0.0f);
    func_09C688(0x2C5, &l2, 0.0f);
    p = &D_001B35DC;
    a = func_0965A0(&l1);
    b = func_0965A0(&l2);
    t = D_001B24CC;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001B24CC == 1.0f) {
        D_001B24B8 = 2;
    }
}
