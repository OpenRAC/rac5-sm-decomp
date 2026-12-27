/* RAC5 role
 * Symbol: func_0BD9F0
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0BD870 drive D_001B38DC. Only the
 *   zero endpoint calls func_0181E0.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0BE748
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_001B27CC;
extern float D_001B38DC;
extern int D_001B27B8;

extern int func_09BE08(int id, struct Loc0CF320 *out, float f);
extern int func_095D20(struct Loc0CF320 *l);
extern int func_0A40A8(int a);
extern void func_0181E0(int a, int b);

void func_0BD9F0(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001B27CC = D_001B27CC - 0.72f;
    if (D_001B27CC < 0.0f) {
        D_001B27CC = 0.0f;
    }
    func_09BE08(0x2C4, &l1, 0.0f);
    func_09BE08(0x2C5, &l2, 0.0f);
    p = &D_001B38DC;
    a = func_095D20(&l1);
    b = func_095D20(&l2);
    t = D_001B27CC;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001B27CC == 0.0f) {
        D_001B27B8 = 0;
        func_0A40A8(0);
        func_0181E0(4, 0);
    }
}
