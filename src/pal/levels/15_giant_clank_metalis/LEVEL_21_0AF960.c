/* RAC5 role
 * Symbol: func_0AF960
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0AF7E0 drive D_0015922C. Only the
 *   zero endpoint calls func_016A10.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B0698
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_0015811C;
extern float D_0015922C;
extern int D_00158108;

extern int func_08EFD0(int id, struct Loc0CF320 *out, float f);
extern int func_088F48(struct Loc0CF320 *l);
extern int func_096530(int index);
extern void func_016A10(int a, int b);

void func_0AF960(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0015811C = D_0015811C - 0.72f;
    if (D_0015811C < 0.0f) {
        D_0015811C = 0.0f;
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
    if (D_0015811C == 0.0f) {
        D_00158108 = 0;
        func_096530(0);
        func_016A10(4, 0);
    }
}
