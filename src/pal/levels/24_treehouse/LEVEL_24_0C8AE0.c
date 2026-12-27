/* RAC5 role
 * Symbol: func_0C8AE0
 * Name: SlideVendorPanelIn
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Advances the blend by 0.72 up to one, easing the panel from the center of
 *   rectangle 0x2C4 to 0x2C5. Sets state two on arrival.
 * Evidence: func_0A1EF8 supplies both centers. A cubic curve sets D_001D522C, which
 *   func_0C8C60 moves back.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C9868
 */
struct Loc0CF1A0 {
    char pad[16];
};

extern float D_001D411C;
extern float D_001D522C;
extern int D_001D4108;

extern int func_0A7F80(int id, struct Loc0CF1A0 *out, float f);
extern int func_0A1EF8(struct Loc0CF1A0 *l);

void func_0C8AE0(void)
{
    struct Loc0CF1A0 l1;
    struct Loc0CF1A0 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001D411C = D_001D411C + 0.72f;
    if (D_001D411C > 1.0f) {
        D_001D411C = 1.0f;
    }
    func_0A7F80(0x2C4, &l1, 0.0f);
    func_0A7F80(0x2C5, &l2, 0.0f);
    p = &D_001D522C;
    a = func_0A1EF8(&l1);
    b = func_0A1EF8(&l2);
    t = D_001D411C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001D411C == 1.0f) {
        D_001D4108 = 2;
    }
}
