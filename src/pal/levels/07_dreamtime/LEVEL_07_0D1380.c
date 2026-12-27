/* RAC5 role
 * Symbol: func_0D1380
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0D1200 drive D_002188AC. Only the
 *   zero endpoint calls func_01AEE8.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D2168
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_0021779C;
extern float D_002188AC;
extern int D_00217788;

extern int func_0B0708(int id, struct Loc0CF320 *out, float f);
extern int func_0AA680(struct Loc0CF320 *l);
extern int func_0B8080(int a);
extern void func_01AEE8(int a, int b);

void func_0D1380(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_0021779C = D_0021779C - 0.72f;
    if (D_0021779C < 0.0f) {
        D_0021779C = 0.0f;
    }
    func_0B0708(0x2C4, &l1, 0.0f);
    func_0B0708(0x2C5, &l2, 0.0f);
    p = &D_002188AC;
    a = func_0AA680(&l1);
    b = func_0AA680(&l2);
    t = D_0021779C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_0021779C == 0.0f) {
        D_00217788 = 0;
        func_0B8080(0);
        func_01AEE8(4, 0);
    }
}
