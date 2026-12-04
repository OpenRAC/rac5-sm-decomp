/* USA LEVEL_16.REL:0x177F88. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Matrix {
    Vec right;
    float right_w;
    Vec up;
    float up_w;
    Vec forward;
    float forward_w;
    Vec position;
    float position_w;
} Matrix;

extern float sqrtf(float);

static __inline__ float length_squared(Vec *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale_vec(Vec *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void normalize(Vec *v)
{
    float len_sq = length_squared(v);

    if (len_sq >= 2.3841858e-7f)
        scale_vec(v, 1.0f / sqrtf(len_sq));
}

static __inline__ void cross(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

typedef struct PathPoint {
    Vec position;
    float w;
} PathPoint;

typedef struct Path {
    char pad00[4];
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct FlightState {
    char pad00[0xC];
    Matrix *target;
    char pad10[8];
    Path *path;
    char pad1C[0x14];
    unsigned char next;
    char pad31[3];
    float speed;
    Vec step;
} FlightState;

typedef struct Object {
    char pad00[0x54];
    FlightState *flight;
} Object;

extern float D_0019AD24;
extern float D_001D83F8[3];

static __inline__ void adjust_axis(float *axis, float *step, float desired)
{
    float gain = D_001D83F8[0];
    float damping = D_001D83F8[1];
    float limit = D_001D83F8[2];
    int count = (int)(D_0019AD24 * 59.998802f);
    int max_steps = 2;
    int *steps = count > 1 ? &max_steps : &count;
    int i = *steps;

    if (i > 0) {
        do {
            *step = (desired - *axis) * gain - *step * damping;
            if (*step > limit)
                *step = limit;
            else if (*step < -limit)
                *step = -limit;
            *axis += *step;
        } while (--i);
    }
}

void func_177F88(Object *object)
{
    FlightState *flight = object->flight;
    Matrix *target = flight->target;
    Vec to_point;
    float distance, squared;
    const PathPoint *point;

    if (flight->next >= flight->path->count)
        return;
    point = &flight->path->points[flight->next];
    to_point.x = point->position.x - target->position.x;
    to_point.y = point->position.y - target->position.y;
    to_point.z = point->position.z - target->position.z;
    squared = length_squared(&to_point);
    if (squared < 2.3841858e-7f)
        distance = 0.0f;
    else {
        distance = sqrtf(squared);
        scale_vec(&to_point, 1.0f / distance);
    }
    target->position.x += target->up.x * flight->speed;
    target->position.y += target->up.y * flight->speed;
    target->position.z += target->up.z * flight->speed;
    adjust_axis(&target->up.x, &flight->step.x, to_point.x);
    adjust_axis(&target->up.y, &flight->step.y, to_point.y);
    adjust_axis(&target->up.z, &flight->step.z, to_point.z);
    cross(&target->forward, &target->right, &target->up);
    normalize(&target->forward);
    cross(&target->right, &target->up, &target->forward);
    flight->speed += 0.007222223f;
    if (distance < 1.0f)
        ++flight->next;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1340/1336 bytes and 274 differing words. First difference at +0x4.
 * Trace each axis through its clamp and subsequent normalization.
 */
