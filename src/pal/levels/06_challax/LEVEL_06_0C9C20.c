/* RAC5 role
 * Symbol: func_0C9C20
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0C9AA0 drive D_001F34AC. Only the
 *   zero endpoint calls func_019028.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0CA9F8
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_001F239C;
extern float D_001F34AC;
extern int D_001F2388;

extern int func_0A8ED8(int id, struct Loc0CF320 *out, float f);
extern int func_0A2E50(struct Loc0CF320 *l);
extern int func_0B0848(int a);
extern void func_019028(int a, int b);

void func_0C9C20(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001F239C = D_001F239C - 0.72f;
    if (D_001F239C < 0.0f) {
        D_001F239C = 0.0f;
    }
    func_0A8ED8(0x2C4, &l1, 0.0f);
    func_0A8ED8(0x2C5, &l2, 0.0f);
    p = &D_001F34AC;
    a = func_0A2E50(&l1);
    b = func_0A2E50(&l2);
    t = D_001F239C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001F239C == 0.0f) {
        D_001F2388 = 0;
        func_0B0848(0);
        func_019028(4, 0);
    }
}
