/* RAC5 role
 * Symbol: func_1A4990
 * Name: UpdateFlare
 * Kind: descriptive
 * Subsystem: Effects / Flare
 * Confidence: medium
 * Behavior: Per-frame update of a glowing object with two states. In state 0
 *   it fades out, hides the object at zero, and after the timer runs out plays
 *   a sound and switches to state 1 for 60 frames. In state 1 it fades in to
 *   full opacity and returns to state 0 for 120 frames when the timer ends. In
 *   both states it then emits particles at a fixed interval from its origin
 *   and calls the hit callback of every listed object that is closer than the
 *   radius given for it plus 0.75. Returns nothing.
 * Evidence: The alpha at offset 0x20 of the state is written into the top
 *   byte of the color at 0x68, func_083E30 is the sound start called with
 *   D_003AFF5C, and func_0E7BD8 receives the whole number of particles and
 *   their spacing. Which object uses it, and what the amount 1 and kind 4
 *   passed to the callback mean, is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A4990; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A4990 */
extern float floorf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x14];
    float a;
    float b;
    float c;
    float d;
} Sound;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    int (*hit)(Obj *o, int kind, int amount, int c, int d, Obj *source, float force);
} Class;

typedef struct {
    Obj *obj;
    int w04;
} Entry;

typedef struct {
    Entry entries[8];
    char pad40[4];
    unsigned char count;
} List;

typedef struct {
    char pad00[8];
    Vec3 origin;
    char pad14[8];
    float phase;
    float alpha;
} Flare;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    unsigned char b44;
    unsigned char state;
    char pad46[0x12];
    void *data;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct {
    char pad00[0x14];
    float radius;
} Target;

typedef struct {
    Obj *obj;
    float spread;
    float scale;
    char *table;
} Params;

typedef struct {
    Vec3 *points;
    int count;
} Points;

extern Sound *D_003AFF5C;
extern char D_003B1AA0[];
extern void func_083E30(Obj *o, Sound *sound, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_0E7BD8(Points *points, Params *params, int count, float start, float step);

static __inline__ float *Min(float *a, float *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void Raise(float *value, float step, float limit)
{
    float next = *value + step;

    *value = *Min(&limit, &next);
}

static __inline__ void SetAlpha(Obj *o, float alpha)
{
    o->color = ((int)(alpha * 127.0f) << 24) | 0xFFFFFF;
}

static __inline__ void Emit(Vec3 *points, float *phase, Params *params, float interval, float low)
{
    Points p;
    float start;
    float t;
    float n;

    start = *phase;
    t = start + 1.0f / interval;
    n = floorf(t);
    if (n > low) {
        p.points = points;
        p.count = 1;
        func_0E7BD8(&p, params, (int)n, (1.0f - start) * interval, interval);
        *phase = t - n;
    } else {
        *phase = t;
    }
}

void func_1A4990(Obj *o, Obj *owner, Target *targets)
{
    Flare *flare;
    Params params;
    unsigned int count;
    unsigned int i;
    Obj *target;
    Vec3 *pos;
    float dx;
    float dz;
    float range;

    flare = o->data;
    o->flags &= ~0x20;
    o->timer -= 1.0f;
    if (o->state == 0) {
        flare->alpha -= 0.06666667f;
        if (flare->alpha <= 0.0f) {
            flare->alpha = 0.0f;
            o->flags |= 0x20;
        } else {
            SetAlpha(o, flare->alpha);
        }
        if (!(o->timer <= 0.0f)) {
            return;
        }
        o->state = 1;
        o->timer = 60.0f;
        if (D_003AFF5C != 0) {
            func_083E30(o, D_003AFF5C, 0, 0, 0, 0, 0, 1, D_003AFF5C->a, D_003AFF5C->b, D_003AFF5C->c, D_003AFF5C->d);
        }
    } else {
        o->flags &= ~0x20;
        Raise(&flare->alpha, 0.06666667f, 1.0f);
        SetAlpha(o, flare->alpha);
        if (o->timer <= 0.0f) {
            o->state = 0;
            o->timer = 120.0f;
            return;
        }
    }
    pos = &o->pos;
    params.obj = o;
    params.spread = 0.52359877f;
    params.scale = 1.0f;
    params.table = D_003B1AA0;
    Emit(&flare->origin, &flare->phase, &params, 0.29999998f, 0.0f);
    count = ((List *)owner->data)->count;
    for (i = 0; i < count; i++) {
        target = ((List *)owner->data)->entries[i].obj;
        if (target->cls->hit != 0) {
            dx = target->pos.x - pos->x;
            dz = target->pos.z - pos->z;
            range = targets[i].radius + 0.75f;
            if (dx * dx + dz * dz <= range * range) {
                target->cls->hit(target, 4, 1, 0, 0, o, 0.0f);
            }
        }
    }
}
