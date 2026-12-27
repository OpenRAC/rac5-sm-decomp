/* RAC5 role
 * Symbol: func_1772D8
 * Name: UpdateGiantClankRocket
 * Kind: descriptive
 * Subsystem: Weapons / Projectile
 * Confidence: high
 * Behavior: Counts the rocket's lifetime down by one and removes it at zero.
 *   Otherwise steers it, moves it 0.5 along its direction and, on a hit,
 *   notifies a struck object through its class callback, starts effect 24 at
 *   the rocket position and removes the rocket. Without a hit it rebuilds the
 *   axes around the direction, extends the trail effect from the previous
 *   position to the current one and stores the current position.
 * Evidence: The class callback table names this slot
 *   GiantClankRocket::update; func_177788 moves the object and fills the hit
 *   record, func_07CCA0 releases the object and func_0F0290 receives the two
 *   positions, the axes and the previous effect. The two integer arguments of
 *   the hit callback are still unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x178638
 */

/* LEVEL_10.REL:0x178638 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Obj;

typedef struct Cls {
    char pad00[0x20];
    void (*hit)(struct Obj *t, int a, int b, float *point, float amount, float *dir, struct Obj *src);
} Cls;

typedef struct Target {
    char pad00[0x40];
    Cls *cls;
    char pad44[0x59C - 0x44];
    int w59C;
} Target;

typedef struct Hit {
    char pad00[0x10];
    Target *t;
    int kind;
    float v[3];
} Hit;

typedef struct Mat {
    char pad00[0x10];
    float a10[4];
    float a20[4];
} Mat;

typedef struct Effect Effect;

typedef struct State {
    Target *owner;
    char pad04[0x10];
    Effect *effect;
    float at18[3];
} State;

typedef struct Obj {
    char pad00[0x20];
    float at20[3];
    char pad2C[4];
    float pos[3];
    char pad3C[0x58 - 0x3C];
    State *state;
    char pad5C[0x70 - 0x5C];
    float f70;
} Obj;

extern void func_177560(Obj *o);
extern int func_177788(Obj *o, Hit *h, float *dir, int other, float distance);
extern void func_0EF270(unsigned int index, float *pos);
extern void func_07CCA0(Obj *o, int notify);
extern Mat *func_000F68(void);
extern void func_124EF8(float *o1, float *o2, float *fwd, float *up, float *alt);
extern Effect *func_0F0290(unsigned int index, const float *from, const float *to, const float *axes, Effect *effect);

static __inline__ void Copy3(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void BuildAxes(float *axes, float *dir)
{
    Mat *m = func_000F68();

    func_124EF8(axes, axes + 3, dir, m->a20, m->a10);
    Copy3(axes + 6, dir);
}

void func_1772D8(Obj *o)
{
    Hit h;
    float point[4];
    float axes[9];
    State *s;
    Target *t;
    float f;
    int other;

    f = o->f70 - 1.0f;
    o->f70 = f;
    if (f <= 0.0f) {
        func_07CCA0(o, 1);
        return;
    }
    func_177560(o);
    s = o->state;
    if (s->owner != 0) {
        other = s->owner->w59C;
    } else {
        other = 0;
    }
    if (func_177788(o, &h, o->at20, other, (0.5f * STEP)) != 0) {
        if (h.kind == 2) {
            Copy3(point, h.v);
            point[3] = 1.0f;
            t = h.t;
            if (t->cls->hit != 0) {
                t->cls->hit((struct Obj *)t, 1, 1, point, 1.0f, o->at20, o);
            }
        }
        func_0EF270(0x18, o->pos);
        func_07CCA0(o, 1);
        return;
    }
    BuildAxes(axes, o->at20);
    s->effect = func_0F0290(3, s->effect != 0 ? s->at18 : o->pos, o->pos, axes, s->effect);
    Copy3(s->at18, o->pos);
}
