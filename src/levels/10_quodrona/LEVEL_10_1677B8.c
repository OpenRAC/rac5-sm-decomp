/* RAC5 role
 * Symbol: func_1677B8
 * Name: UpdateSweptBeam
 * Kind: descriptive
 * Subsystem: Combat / Beam
 * Confidence: medium
 * Behavior: While the owner's beam is active, advances three samples of the
 *   moving point, each one third of a period apart, and restarts a sample from
 *   the current point and step when its period ends. Collects the grid objects
 *   around the three samples, keeps at most 32 that one sample touches with a
 *   radius of 0.5, then destroys the breakable ones and calls the hit handler
 *   of the others with the sample point, the step and strength 30.
 * Evidence: func_095E10 gathers candidates from the two grids of D_00238AF8,
 *   func_01EBB0 and func_111830 test spheres against shapes and collision
 *   mesh, func_0747C8 and func_074828 select and damage the object. Which
 *   enemy or weapon owns the state is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1677B8; one complete USA placement
 */

/* LEVEL_10.REL:0x1677B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 point;
    Vec3 step;
    float phase;
} SweepSample;

typedef struct {
    char pad00[0x94];
    Vec3 point;
    Vec3 step;
    SweepSample samples[3];
    char pad100[0x15];
    unsigned char initialized;
    unsigned char active;
} SweepState;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct {
    char pad00[0x10];
    Shapes *shapes;
    void *mesh;
    char pad18[0x1C];
} Part;

struct Object;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    int (*onHit)(struct Object *object, int kind, int count, Vec4 *point, Vec4 *step, struct Object *owner, float strength);
} Model;

typedef struct Object {
    float transform[16];
    Model *model;
    unsigned char part;
    char pad45[0x13];
    SweepState *state;
} Object;

typedef struct {
    int pad00;
    Object *object;
} Entry;

typedef struct {
    char pad00[0x68];
} Cell;

extern float D_00229390;
extern Cell D_00238AF8[2];
extern Entry **D_00238BC8;

extern void func_119340(Vec4 *low, Vec4 *high, Vec3 *point, float radius);
extern int func_095E10(Entry **list, Cell *cell, Vec4 *low, Vec4 *high, int a, int b);
extern long func_0747C8(Object *object);
extern int func_01EBB0(float radius, Vec3 *point, void *items, int count, Object *object);
extern int func_111830(float radius, Vec3 *point, void *mesh, Object *object);
extern void func_074828(Object *object, float strength, float duration, int cause, int extra, int hitClass);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ Entry **Gather(Vec4 *low, Vec4 *high, int a, int b)
{
    Entry **list = D_00238BC8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_095E10(list, &D_00238AF8[i], low, high, a, b);
    return list;
}

static __inline__ void Bound(Vec4 *low, Vec4 *high, const Vec3 *point, float radius)
{
    low->x = point->x - radius;
    low->y = point->y - radius;
    low->z = point->z - radius;
    high->x = point->x + radius;
    high->y = point->y + radius;
    high->z = point->z + radius;
}

static __inline__ Part *GetPart(Object *object)
{
    return &object->model->parts[object->part];
}

static __inline__ unsigned char Touches(Object *object, Vec3 *point, float radius)
{
    Part *part = GetPart(object);

    if (part->shapes)
        return func_01EBB0(radius, point, part->shapes->items, part->shapes->count, object);
    return func_111830(radius, point, part->mesh, object);
}

void func_1677B8(Object *owner)
{
    Vec4 low;
    Vec4 high;
    Object *hits[32];
    SweepState *state = owner->state;
    Entry **list;
    Entry **base;
    Entry **p;
    Entry **end;
    int n;
    int count;
    int i;

    if (!state->active)
        return;

    if (!state->initialized) {
        float phase = 0.0f;
        int j;

        for (j = 0; j < 3; j++) {
            Copy(&state->samples[j].point, &state->point);
            state->samples[j].phase = phase;
            phase -= D_00229390 / 3.0f;
        }
        state->initialized = 1;
    }

    {
        int j;

        for (j = 0; j < 3; j++) {
            SweepSample *sample = &state->samples[j];
            int restart = sample->phase < 0.0f;

            sample->phase += 1.0f;
            if (sample->phase >= D_00229390) {
                sample->phase = 0.0f;
                restart = 1;
            }
            if (sample->phase >= 0.0f) {
                if (restart) {
                    Copy(&sample->point, &state->point);
                    Copy(&sample->step, &state->step);
                } else {
                    Add(&sample->point, &sample->step);
                }
            }
        }
    }

    Bound(&low, &high, &state->samples[0].point, 0.5f);
    {
        int j;

        for (j = 1; j < 3; j++)
            func_119340(&low, &high, &state->samples[j].point, 0.5f);
    }

    list = Gather(&low, &high, 0x29, 1);
    base = D_00238BC8;
    n = list - base;
    p = base;
    end = base + n;
    count = 0;
    for (; p != end; p++) {
        Object *object = (*p)->object;
        unsigned int j;

        if (object == owner)
            continue;
        if (GetPart(object)->shapes == 0)
            continue;
        if (!func_0747C8(object) && object->model->onHit == 0)
            continue;
        for (j = 0; j < 3; j++) {
            if (state->samples[j].phase >= 0.0f) {
                if (Touches(object, &state->samples[j].point, 0.5f)) {
                    hits[count++] = object;
                    if (count >= 32)
                        goto full;
                    break;
                }
            }
        }
    }
full:

    for (i = 0; i < count; i++) {
        Object *object = hits[i];
        Vec4 point;
        Vec4 step;

        if (func_0747C8(object))
            func_074828(object, 0.0f, 0.0f, 0, 0, 0);
        if (object->model->onHit) {
            Copy((Vec3 *)&point, &state->samples[i].point);
            point.w = 1.0f;
            Copy((Vec3 *)&step, &state->step);
            step.w = 0.0f;
            object->model->onHit(object, 1, 1, &point, &step, owner, 30.0f);
        }
    }
}
