/* RAC5 role
 * Symbol: func_17BE58
 * Name: ExpireHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Counts down the derby health pickup. At expiry starts a group fade, plays
 *   an optional sound and enters mode four for about 30 frames.
 * Evidence: UpdateDerbyPowerupHealth calls this handler. StartGroupFadeOut receives 1.5
 *   and the same tint used by the pulse.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x17D190
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct State {
    char pad[0x54];
    float timer;
    float val58;
    char pad2[0x2C];
    int v88;
} State;
typedef struct Obj {
    char pad[0x45];
    char mode;
    char pad2[0x12];
    State *st;
} Obj;
typedef struct Target {
    char pad[0x14];
    float a, b, c, d;
} Target;
typedef struct Pair {
    int a;
    unsigned int b;
} Pair;
extern Target *D_00250934;
extern void func_21D580(Pair *p);
extern void func_0E8C10(float f, State *s, unsigned int c);
extern void func_088940(Obj *o, Target *t, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);

void func_17BE58(Obj *o)
{
    State *s;
    float t;
    int v;
    Pair p;

    t = o->st->timer - 1.0f;
    v = o->st->v88;
    o->st->timer = t;
    if (t <= 0.0f) {
        p.a = v;
        p.b = 0xFFFF8080;
        s = o->st;
        func_21D580(&p);
        func_0E8C10(1.5f, s, 0xFF8080);
        if (D_00250934 != 0) {
            func_088940(o, D_00250934, D_00250934->a, D_00250934->b, D_00250934->c, D_00250934->d, 0, 0, 0, 0, 0, 1);
        }
        o->mode = 4;
        s->val58 = (36.00071716308594f / STEP);
    }
}
