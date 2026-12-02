/*
 * GNU EE trial: 1208/1204 bytes, 240 differing words, first difference at +0x04.
 * Confirm the grid collection interface and recover the lifetime of the hit-list cursor.
 */
/* Advances three swept samples, checks the grid candidates and delivers hits. */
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

typedef struct Object Object;
typedef struct Shape Shape;
typedef struct Box Box;
typedef void (*HitCallback)(Object *, int, int, Vec4 *, Vec4 *, Object *, float);

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x10];
    ShapeList *shapes;
    Box *box;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    HitCallback onHit;
} ObjectClass;

struct Object {
    float transform[16];
    ObjectClass *type;
    unsigned char part;
    char pad45[0x13];
    SweepState *state;
};

typedef struct {
    char pad00[4];
    Object *object;
} GridNode;

typedef struct {
    char bytes[0x68];
} GridRegion;

extern float D_00229390;
extern GridRegion D_00238AF8[2];
extern GridNode **D_00238BC8;
extern void func_119340(Vec4 *, Vec4 *, Vec3 *, float);
extern int func_095E10(GridNode **, GridRegion *, Vec4 *, Vec4 *, int, int);
extern long long func_0747C8(char *object);
extern int func_01EBB0(float, Vec3 *, Shape *, int, float *);
extern int func_111830(float, Vec3 *, Box *, float *);
extern void func_074828(void *, int, int, int, float, float);

static __inline__ void CopyPoint(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_1677B8(Object *owner)
{
    SweepState *state = owner->state;
    SweepSample *sample;
    Vec4 lower, upper;
    Object *hits[32];
    int hitCount = 0;
    GridNode **cursor;
    GridNode **end;
    GridRegion *region;
    Object *target;
    int i;

    if (!state->active)
        return;

    if (!state->initialized) {
        float interval = D_00229390 / 3.0f;
        float phase = 0.0f;
        for (i = 0; i < 3; ++i) {
            CopyPoint(&state->samples[i].point, &state->point);
            state->samples[i].phase = phase;
            phase -= interval;
        }
        state->initialized = 1;
    }

    for (i = 0; i < 3; ++i) {
        int restart;
        float phase;

        sample = &state->samples[i];
        restart = sample->phase < 0.0f;
        phase = sample->phase + 1.0f;
        sample->phase = phase;
        if (phase >= D_00229390) {
            sample->phase = 0.0f;
            restart = 1;
        }
        if (0.0f <= sample->phase) {
            if (restart) {
                CopyPoint(&sample->point, &state->point);
                CopyPoint(&sample->step, &state->step);
            } else {
                sample->point.x += sample->step.x;
                sample->point.y += sample->step.y;
                sample->point.z += sample->step.z;
            }
        }
    }

    sample = state->samples;
    lower.x = sample->point.x - 0.5f;
    lower.y = sample->point.y - 0.5f;
    lower.z = sample->point.z - 0.5f;
    upper.x = sample->point.x + 0.5f;
    upper.y = sample->point.y + 0.5f;
    upper.z = sample->point.z + 0.5f;
    for (i = 1; i < 3; ++i)
        func_119340(&lower, &upper, &state->samples[i].point, 0.5f);

    end = D_00238BC8;
    for (region = D_00238AF8; region < D_00238AF8 + 2; ++region)
        end += func_095E10(end, region, &lower, &upper, 0x29, 1);
    cursor = D_00238BC8;
    end = cursor + (end - cursor);

    for (; cursor != end; ++cursor) {
        target = (*cursor)->object;
        if (target == owner || target->type->parts[target->part].shapes == 0)
            continue;
        if (!func_0747C8((char *)target) && target->type->onHit == 0)
            continue;

        for (i = 0; i < 3; ++i) {
            Part *part;
            ShapeList *shapes;
            int hit;

            sample = &state->samples[i];
            if (!(0.0f <= sample->phase))
                continue;
            part = &target->type->parts[target->part];
            shapes = part->shapes;
            if (shapes)
                hit = func_01EBB0(0.5f, &sample->point, shapes->shapes,
                                 shapes->count, target->transform);
            else
                hit = func_111830(0.5f, (float *)&sample->point, part->box,
                                 target->transform);
            if ((unsigned char)hit != 0) {
                hits[hitCount++] = target;
                break;
            }
        }
        if (hitCount >= 32)
            break;
    }

    /* The hit loop advances through the state at a sample stride. */
    for (i = 0; i < hitCount; ++i) {
        Vec4 point, step;
        unsigned int sampleAddress = (unsigned int)state->samples + i * sizeof(SweepSample);

        target = hits[i];
        if (func_0747C8((char *)target))
            func_074828(target, 0, 0, 0, 0.0f, 0.0f);
        if (target->type->onHit != 0) {
            sample = (SweepSample *)sampleAddress;
            point.x = sample->point.x;
            point.y = sample->point.y;
            point.z = sample->point.z;
            point.w = 1.0f;
            step.x = state->step.x;
            step.y = state->step.y;
            step.z = state->step.z;
            step.w = 0.0f;
            target->type->onHit(target, 1, 1, &point, &step, owner, 30.0f);
        }
    }
}
