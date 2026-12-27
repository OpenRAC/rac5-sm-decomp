/* RAC5 role
 * Symbol: func_0C6150
 * Name: SlideVendorPanelOut
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Reduces the blend by 0.72 down to zero to slide the panel back to rectangle
 *   0x2C4. On arrival resets the panel state, plays the exit cue and requests state
 *   four.
 * Evidence: The same centers and cubic curve as func_0C5FD0 drive D_001D79AC. Only the
 *   zero endpoint calls func_019338.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C6EC8
 */
struct Loc0CF320 {
    char pad[16];
};

extern float D_001D689C;
extern float D_001D79AC;
extern int D_001D6888;

extern int func_0A5478(int id, struct Loc0CF320 *out, float f);
extern int func_09F3F0(struct Loc0CF320 *l);
extern int func_0ACDE8(int index);
extern void func_019338(int a, int b);

void func_0C6150(void)
{
    struct Loc0CF320 l1;
    struct Loc0CF320 l2;
    int a;
    int b;
    int v;
    float t;
    float t2;
    float *p;

    D_001D689C = D_001D689C - 0.72f;
    if (D_001D689C < 0.0f) {
        D_001D689C = 0.0f;
    }
    func_0A5478(0x2C4, &l1, 0.0f);
    func_0A5478(0x2C5, &l2, 0.0f);
    p = &D_001D79AC;
    a = func_09F3F0(&l1);
    b = func_09F3F0(&l2);
    t = D_001D689C;
    if (t <= 9.999999747378752e-05f) {
        v = a;
    } else if (t >= 0.9990000128746033f) {
        v = b;
    } else {
        t2 = t * t;
        v = (int)((float)(b - a) * (t2 * -2.0f * t + t2 * 3.0f)) + a;
    }
    *p = (float)v;
    if (D_001D689C == 0.0f) {
        D_001D6888 = 0;
        func_0ACDE8(0);
        func_019338(4, 0);
    }
}
