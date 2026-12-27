/* RAC5 role
 * Symbol: func_13EE90
 * Name: AirRaceSentry::moveOnArc
 * Kind: descriptive
 * Subsystem: Air Race / Sentry
 * Confidence: high
 * Behavior: Places an air race sentry on a circular path segment. It rotates
 *   the arm of the segment by the travelled distance, adds the center, and
 *   builds the object matrix from the inward direction, the segment axis
 *   leaned by five degrees and a roll that repeats seven times per lap. It
 *   then normalizes and scales the matrix, stores the position, counts up a
 *   trail timer while the hero is between 2 and 64 units away, adds a trail
 *   point on both sides for each count, and computes eight sample points
 *   around the current distance.
 * Evidence: LEVEL_23:0x13E970, the update callback of the class
 *   AirRaceSentry, calls it in state 1. func_115010 rotates a vector about an
 *   axis; the distance at 0xA8 is divided by the path length at 0x4 after
 *   multiplication with a full turn. func_13ECB0 writes the squared distance
 *   at 0xAC that is compared with 4096 and 4. func_0FCD00 receives the handle
 *   of D_00363618 and the point. The name of the method is inferred.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x140120
 */

/* LEVEL_23.REL:0x140120 */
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
    Vec3 center;
    char pad_0C[0xC];
    Vec3 axis;
    Vec3 arm;
    Vec3 samples[8];
    char pad_90[4];
    float trail;
    float radius;
    char pad_9C[0xC];
    float distance;
    float range;
} Segment;

typedef struct {
    char pad_00[4];
    float length;
} Path;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[0x14];
    Path *path;
    Segment *segment;
} Object;

typedef struct {
    char pad_00[0xC8];
    int handle;
} Trail;

extern Vec3 D_001EAFD8;
extern Vec3 D_001EB008;
extern Vec3 D_001EB028;
extern char D_PAL_L23_00364988[];
extern Trail D_00363618;

extern float fabsf(float x);
extern float fmodf(float x, float y);
extern float sqrtf(float x);
extern void func_0FCD00(int handle, Vec3 *point, char *kind);
extern void func_114BD0(Matrix *out, Vec3 *axis, float angle);
extern void func_115010(Vec3 *out, Vec3 *v, Vec3 *axis, float angle);
extern void func_115DD8(Object *out, Object *in, Matrix *rotation);
extern void func_119A48(Object *out, Object *in, int mode, float x, float y, float z);
extern void func_13ECB0(Object *object);
extern void func_13EE60(Object *object);

/* One-byte truth value. */
typedef struct {
    unsigned char value;
} Flag;

static inline unsigned char IsNear(float a, float b)
{
    Flag near;

    near.value = fabsf(a - b) <= 1e-05f;
    return near.value;
}

static inline unsigned char IsEqual(const Vec3 *a, const Vec3 *b)
{
    Flag equal;

    equal.value = IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
    return equal.value;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

static inline void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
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

static inline float ToAngle(float distance, float length)
{
    return distance * 6.2831855f / length;
}

static inline void Wrap(float *out, const float *v, const float *low, const float *high)
{
    if (*v < *low) {
        *out = *high - (*low - *v);
    } else if (*v > *high) {
        *out = *low + (*v - *high);
    }
}

void func_13EE90(Object *object)
{
    Path *path = object->path;
    Segment *segment = object->segment;
    Vec3 point;
    Vec3 inward;
    Vec3 side;
    Vec3 up;
    Matrix rotation;
    float roll;
    unsigned char i;

    func_115010(&point, &segment->arm, &segment->axis, ToAngle(segment->distance, path->length));
    Add(&point, &segment->center, &point);
    Subtract(&inward, &segment->center, &point);
    if (IsEqual(&inward, &D_001EAFD8))
        Copy(&inward, &D_001EB028);
    if (IsEqual(&inward, &segment->axis)) {
        if (!IsEqual(&D_001EB028, &segment->axis))
            Cross(&inward, &D_001EB028, &segment->axis);
        else
            Cross(&inward, &D_001EB008, &segment->axis);
    }
    Cross(&side, &inward, &segment->axis);
    func_115010(&up, &segment->axis, &side, 0.08726647f);
    Copy((Vec3 *)&object->up, &up);
    Cross((Vec3 *)&object->right, (Vec3 *)&object->up, &inward);
    Cross((Vec3 *)&object->forward, (Vec3 *)&object->right, (Vec3 *)&object->up);
    roll = fmodf(segment->distance * 43.9823f / path->length, 6.2831855f);
    func_114BD0(&rotation, &up, roll);
    func_115DD8(object, object, &rotation);
    Normalize((Vec3 *)&object->right);
    Normalize((Vec3 *)&object->up);
    Normalize((Vec3 *)&object->forward);
    func_119A48(object, object, 0, segment->radius, segment->radius, segment->radius);
    Copy((Vec3 *)&object->position, &point);
    func_13ECB0(object);
    if (segment->range <= 4096.0f && segment->range > 4.0f)
        segment->trail += 30.0f * (1.0f / 25);
    while (segment->trail > 0.0f) {
        Vec3 tip;

        segment->trail -= 1.0f;
        Add(&tip, (Vec3 *)&object->position, (Vec3 *)&object->up);
        func_0FCD00(D_00363618.handle, &tip, D_PAL_L23_00364988);
        Subtract(&tip, (Vec3 *)&object->position, (Vec3 *)&object->up);
        func_0FCD00(D_00363618.handle, &tip, D_PAL_L23_00364988);
    }
    for (i = 0; i < 8; i++) {
        float distance = segment->distance + (i / 7.0f - 0.5f) * 25.0f;
        float low = 0.0f;

        Wrap(&distance, &distance, &low, &path->length);
        func_115010(&segment->samples[i], &segment->arm, &segment->axis, ToAngle(distance, path->length));
        Add(&segment->samples[i], &segment->center, &segment->samples[i]);
    }
    func_13EE60(object);
}
