/* RAC5 role
 * Symbol: func_199F50
 * Name: SentryTurret01Shot::update
 * Kind: recovered
 * Subsystem: Enemies / Sentry turret
 * Confidence: high
 * Behavior: Per-frame update of a shot of the sentry turret. It moves the
 *   shot by its velocity with a third of the difficulty factor, queues it for
 *   drawing and advances its clock by the same step. It forgets the shooter or
 *   the target when that object is no longer active, and removes the shot when
 *   it has hit something.
 * Evidence: The class table of the module names this function as the update
 *   callback of SentryTurret01Shot. func_0252D8 gives the factor 1, 0.9, 0.8
 *   or 0.7 of the difficulty, func_0921E8 appends func_19A678, which draws the
 *   glow, to the draw list, func_19A270 tests the damage box and func_076268
 *   removes an object. Which of the two links is the shooter is not
 *   established.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x19B450
 */

/* LEVEL_06.REL:0x19B450 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Link;

typedef struct {
    char pad00[8];
    Link *second;
    Link *first;
    float timer;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 vel;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x18];
    State *state;
} Obj;

extern float func_0252D8(void);
extern void func_0921E8(void (*handler)(const void *view, const Obj *o), Obj *o, int a2, int a3);
extern void func_076268(Obj *o, int a1);
extern int func_19A270(Obj *o);
extern void func_19A678(const void *view, const Obj *o);

static __inline__ void AddScaled(Vec3 *p, Vec3 *v, float k)
{
    Vec3 d;

    d.x = k * v->x;
    d.y = k * v->y;
    d.z = k * v->z;
    p->x += d.x;
    p->y += d.y;
    p->z += d.z;
}

void func_199F50(Obj *o)
{
    State *s = o->state;
    float k;

    k = func_0252D8() * (0.33333334f * STEP);
    AddScaled(&o->pos, &o->vel, k);
    func_0921E8(func_19A678, o, 0, 0);
    s->timer = s->timer + k;
    if (s->first != 0) {
        if ((s->first->flags & 7) != 1) {
            s->first = 0;
        }
    }
    if (s->second != 0) {
        if ((s->second->flags & 6) != 0) {
            s->second = 0;
        }
    }
    if (func_19A270(o) != 0) {
        func_076268(o, 1);
    }
}
