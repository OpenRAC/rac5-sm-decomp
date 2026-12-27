/* RAC5 role
 * Symbol: func_0BE2F0
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0BE170 drive D_001B35DC. Only the
 *   zero endpoint calls func_018898.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BF048
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_001B24CC;
extern float D_001B35DC;
extern int D_001B24B8;

extern int func_09C688(int id, struct Loc0CF320 *out, float f);
extern int func_0965A0(struct Loc0CF320 *l);
extern int func_0A4928(int a);
extern void func_018898(int a, int b);

void func_0BE2F0(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001B24CC = D_001B24CC - 0.72f;
    if (D_001B24CC < 0.0f) {
        D_001B24CC = 0.0f;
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
    if (D_001B24CC == 0.0f) {
        D_001B24B8 = 0;
        func_0A4928(0);
        func_018898(4, 0);
    }
}
