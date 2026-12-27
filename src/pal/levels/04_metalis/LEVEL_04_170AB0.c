/* RAC5 role
 * Symbol: func_170AB0
 * Name: ExpireHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Counts down the derby health pickup. At expiry starts a group fade, plays
 *   an optional sound and enters mode four for about 30 frames.
 * Evidence: UpdateDerbyPowerupHealth calls this handler. StartGroupFadeOut receives 1.5
 *   and the same tint used by the pulse.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x171DD8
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
extern Target *D_00220E4C;
extern void func_1F3210(Pair *p);
extern void func_0E3500(float f, State *s, unsigned int c);
extern void func_083E30(Obj *o, Target *t, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);

void func_170AB0(Obj *o)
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
        func_1F3210(&p);
        func_0E3500(1.5f, s, 0xFF8080);
        if (D_00220E4C != 0) {
            func_083E30(o, D_00220E4C, D_00220E4C->a, D_00220E4C->b, D_00220E4C->c, D_00220E4C->d, 0, 0, 0, 0, 0, 1);
        }
        o->mode = 4;
        s->val58 = (36.00071716308594f / STEP);
    }
}
