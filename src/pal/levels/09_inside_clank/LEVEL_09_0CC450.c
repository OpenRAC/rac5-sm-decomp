/* RAC5 role
 * Symbol: func_0CC450
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A5930 supplies both centers. A cubic curve sets D_001EE3AC, which
 *   func_0CC5D0 moves back.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0CD238
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001ED29C;
extern float D_001EE3AC;
extern int D_001ED288;

extern int func_0AB9B8(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A5930(struct Loc0CF1A0 *l);

void func_0CC450(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001ED29C = D_001ED29C + 0.72f;
    if (D_001ED29C > 1.0f) {
        D_001ED29C = 1.0f;
    }
    func_0AB9B8(0x2C4, &l1, 0.0f);
    func_0AB9B8(0x2C5, &l2, 0.0f);
    p = &D_001EE3AC;
    a = func_0A5930(&l1);
    b = func_0A5930(&l2);
    t = D_001ED29C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001ED29C == 1.0f) {
        D_001ED288 = 2;
    }
}
