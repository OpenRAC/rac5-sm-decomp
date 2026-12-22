/* RAC5 role
 * Symbol: func_16BC48
 * Name: ElectroshockWave_update
 * Kind: descriptive
 * Subsystem: Weapons / Electroshock wave
 * Confidence: high
 * Behavior: Per-frame update of an expanding shock ring. After a delay the
 *   first pass sets up nineteen ribbons, clears the object time and applies
 *   one wave of damage chosen by the kind; later passes widen the radius by
 *   0.35, lower the opacity and remove the object once the duration and the
 *   fade time have run out, handle the ring effect for kinds 2 and 3, and
 *   extend each ribbon by one segment between two neighbouring points of the
 *   circle. Returns nothing.
 * Evidence: The function is the update slot of the class ElectroshockWave;
 *   func_0ED158 initialises the ribbons, func_16BFD0 receives radius 4.75 or
 *   3.5, func_07C670 removes the object, and D_00395D68 is a table of twenty
 *   circle directions scaled by the radius before func_0ED3D8 is called. The
 *   settings copied to each ribbon are not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x16BC48; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x16BC48 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[0x1C];
} Ribbon;

typedef struct {
    Vec3 pos;
    Vec3 dir;
    float width;
    float time;
} Point;

typedef struct {
    float radius;
    char pad04[4];
    char settings[0xC];
    unsigned int color;
    char pad18[0x14];
    Ribbon ribbons[19];
    float duration;
    float fade;
    int fade_step;
    float delay;
    int kind;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char phase;
    char pad46[0x12];
    State *state;
    char pad5C[0x14];
    float time;
} Obj;

extern int D_002077C4;
extern Vec2 D_00395D68[20];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0ED158(void *ribbon, int texture, void *settings);
extern void func_0ED3D8(Ribbon *ribbon, Point *point, int split, float step);
extern void func_16BFD0(Obj *o, int wave, float radius);
extern void func_16C298(Obj *o, int mode, float outer, float inner);
extern void func_07C670(Obj *o, int notify);

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void RingStart(Vec3 *out, const Vec3 *center, const Vec2 *direction, float radius, float y)
{
    float x = direction->x * radius;
    float z = direction->z * radius;

    out->x = center->x + x;
    out->z = center->z + z;
    out->y = y;
}

static inline void RingPoint(Vec3 *out, const Vec3 *center, const Vec2 *direction, float radius, float y)
{
    out->x = center->x + direction->x * radius;
    out->y = y;
    out->z = center->z + direction->z * radius;
}

void func_16BC48(Obj *o)
{
    State *state = o->state;
    Vec3 previous;
    Point point;
    Vec3 next;
    float height;
    float inverse;
    unsigned int j;
    unsigned int i;

    state->delay -= 1.0f;
    if (state->delay > 0.0f)
        return;
    if (o->phase == 0) {
        for (j = 0; j < 19; j++)
            func_0ED158(&state->ribbons[j], D_002077C4, state->settings);
        o->time = 0.0f;
        o->phase++;
        if (state->kind == 0)
            func_16BFD0(o, 0, 4.75f);
        else if (state->kind == 1)
            func_16BFD0(o, 1, 3.5f);
        return;
    }
    state->duration -= 0.03333333507180214f;
    state->radius += 0.35f;
    if (state->duration <= 0.0f) {
        state->fade -= 0.03333333507180214f;
        state->color = WithAlpha(state->color, (state->color >> 24) - state->fade_step);
        if (state->fade <= 0.0f) {
            func_07C670(o, 1);
            return;
        }
    }
    if (state->kind == 2 || state->kind == 3)
        func_16C298(o, state->kind, state->radius, state->radius - 1.0f);
    height = o->pos.y;
    RingStart(&previous, &o->pos, &D_00395D68[0], state->radius, height);
    point.width = state->radius;
    point.pos.y = height;
    inverse = 0.0f;
    point.time = 0.0f;
    for (i = 1; i < 20; i++) {
        RingPoint(&next, &o->pos, &D_00395D68[i], state->radius, point.pos.y);
        Sub(&point.dir, &previous, &next);
        AddScaled(&point.pos, &next, &point.dir, 0.5f);
        if (i == 1)
            inverse = 1.0f / sqrtf(point.dir.x * point.dir.x + point.dir.z * point.dir.z);
        Scale(&point.dir, inverse);
        func_0ED3D8(&state->ribbons[i - 1], &point, 0, fabsf(o->pos.y - point.pos.y) * 0.1f);
        Copy(&previous, &next);
    }
}
