/* RAC5 role
 * Symbol: func_138C00
 * Name: PulseRaceMine
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Advances the warning pulse by 1/25 second scaled by the mine's rate. Triggers
 *   the configured sound once per active interval and varies the tint along a sine curve.
 * Evidence: AirRaceMineUpdate calls this routine. The phase wraps at two and the fired
 *   flag resets outside the range used by TintObject.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x139E80
 */
typedef struct {
    char pad0[0x14];
    float a, b, c, d;
} Fx;
typedef struct {
    char pad0[0x1D8];
    float phase;
    char pad1DC[8];
    float rate;
    char pad1E8[0x1FD - 0x1E8];
    unsigned char fired;
} St;
typedef struct {
    char pad0[0x58];
    St *st;
} Obj;
extern char D_002025C0[];
extern Fx *D_00363000;
extern float fmodf(float x, float y);
extern float sinf(float x);
extern void func_077DD0(Obj *o, Fx *q, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);
extern void func_070AF8(Obj *o, int color, int a, int b);

void func_138C00(Obj *o)
{
    St *s;
    Fx *q;
    float lo;
    float hi;
    float t;

    char *d;

    d = D_002025C0;
    s = o->st;
    if (s != 0 && d != 0) {
        s->phase = s->phase + (s->rate * 4.0f + 1.0f) * (1.0f / 25.0f);
        t = fmodf(s->phase, 2.0f);
        s->phase = t;
        hi = t * 0.5f;
        lo = s->rate * 0.39999998f + 0.3f;
        if (hi <= lo) {
            if (s->fired == 0) {
                s->fired = 1;
                q = D_00363000;
                if (q != 0)
                    func_077DD0(o, q, q->a, q->b, q->c, q->d, 0, 0, 0, 0, 0, 1);
            }
            t = sinf(hi * 3.1415927f / lo);
            func_070AF8(o, (int)((t * 0.8f + 1.1f) * 128.0f) | 0xFF000000, 1, 0);
        } else {
            s->fired = 0;
        }
    }
}
