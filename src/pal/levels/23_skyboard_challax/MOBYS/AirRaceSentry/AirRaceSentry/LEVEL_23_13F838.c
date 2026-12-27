/* RAC5 role
 * Symbol: func_13F838
 * Name: UpdateFlightAlongCurve
 * Kind: descriptive
 * Subsystem: Enemies / Air race sentry
 * Confidence: medium
 * Behavior: Moves an object along a curve segment: an eased position between
 *   start and end is computed from the segment time, the object is rotated
 *   about the segment axis by the distance moved divided by the radius, its
 *   basis is normalized and scaled, and it is placed at the new position.
 *   While the trail counter is positive a trail point is added on both sides
 *   of the object, and eight sample points around the current time are stored
 *   in the segment.
 * Evidence: func_114BD0 builds the rotation from the axis and the angle,
 *   func_115DD8 applies it and func_119A48 scales the basis by the radius;
 *   func_0FCD00 receives the handle in D_00363618 and the point beside the
 *   object. func_13ECB0 and func_13EE60 are the distance check and visibility
 *   test of the same object. The meaning of the value compared with 4096 is
 *   not certain.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x140AC8
 */

/* LEVEL_23.REL:0x140AC8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 axis;
    Vec3 direction;
    Vec3 samples[8];
    char pad_90[4];
    float trail;
    float radius;
    char pad_9C[0xC];
    float time;
    float range;
} Segment;

typedef struct {
    char pad_00[4];
    float duration;
} Timing;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[0x14];
    Timing *timing;
    Segment *segment;
} Object;

typedef struct {
    char pad_00[0xC8];
    int handle;
} Trail;

extern float sqrtf(float x);
extern Trail D_00363618;
extern char D_PAL_L23_00364988[];
extern Vec3 D_001EAFD8;
extern void func_0FCD00(int handle, Vec3 *point, char *kind);
extern void func_114BD0(Matrix *out, Vec3 *axis, float angle);
extern void func_115DD8(Object *out, Object *in, Matrix *rotation);
extern void func_119A48(Object *out, Object *in, int mode, float x, float y, float z);
extern void func_13ECB0(Object *object);
extern void func_13EE60(Object *object);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Ease(float t)
{
    if (t >= 0.75f)
        return (1.0f - t) * 8.0f * (1.0f - t);
    if (t >= 0.5f)
        return (0.146447f - t) * -8.0f * (0.85355f - t);
    if (t >= 0.25f)
        return (t - 0.85355f) * -8.0f * (t - 0.146447f);
    return t * 8.0f * t;
}

static inline float Wrap(float value, float *low, float *high)
{
    if (value < *low)
        return *high - (*low - value);
    if (value > *high)
        return *low + (value - *high);
    return value;
}

static inline float EaseAt(float time, float duration)
{
    return Ease(time / duration);
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Interpolate(Vec3 *out, Vec3 *a, Vec3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float inverse;

    if (square < 2.3841858e-07f)
        return;
    inverse = 1.0f / Sqrt(square);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void func_13F838(Object *object)
{
    Timing *timing = object->timing;
    Segment *segment = object->segment;
    Vec3 target;
    Vec3 position;
    Vec3 up;
    Vec3 step;
    Matrix rotation;
    float distance;
    float weight;
    float angle;
    unsigned char i;

    Copy(&position, (Vec3 *)&object->position);
    Copy(&up, (Vec3 *)&object->up);
    weight = EaseAt(segment->time, timing->duration);
    Interpolate(&target, &segment->start, &segment->end, weight);
    Subtract(&step, &target, (Vec3 *)&object->position);
    distance = Length(&step);
    distance = Dot(&step, &segment->direction) > 0.0f ? distance : -distance;
    angle = distance / (segment->radius * -2.0f);
    func_114BD0(&rotation, &segment->axis, angle);
    Copy((Vec3 *)&object->position, &D_001EAFD8);
    func_115DD8(object, object, &rotation);
    Normalize((Vec3 *)&object->right);
    Normalize((Vec3 *)&object->up);
    Normalize((Vec3 *)&object->forward);
    func_119A48(object, object, 0, segment->radius, segment->radius, segment->radius);
    Copy((Vec3 *)&object->position, &target);
    func_13ECB0(object);
    if (segment->range <= 4096.0f && segment->range > 4.0f)
        segment->trail += 30.0f * (1.0f / 25.0f);
    while (segment->trail > 0.0f) {
        Vec3 point;

        segment->trail -= 1.0f;
        Add(&point, (Vec3 *)&object->position, (Vec3 *)&object->up);
        func_0FCD00(D_00363618.handle, &point, D_PAL_L23_00364988);
        Subtract(&point, (Vec3 *)&object->position, (Vec3 *)&object->up);
        func_0FCD00(D_00363618.handle, &point, D_PAL_L23_00364988);
    }
    for (i = 0; i < 8; i++) {
        float time = segment->time + (i / 7.0f - 0.5f) * 25.0f;
        float low = 0.0f;

        time = Wrap(time, &low, &timing->duration);
        time = time / timing->duration;
        Interpolate(&segment->samples[i], &segment->start, &segment->end, Ease(time));
    }
    func_13EE60(object);
}
