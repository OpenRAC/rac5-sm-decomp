/* USA LEVEL_16:0x1505F0. Adjust velocity and spin on a collision response.
 *
 * The divpad build differs at the entry stack frame. Revisit register
 * lifetimes across vector normalization and the spin response while
 * preserving the NaN tests and random draw order.
 * The divpad link emits 1160 of 1240 bytes, with 304 differing words from +0x0.
 */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Motion {
    char pad0[0x8];
    Vec velocity;
    Vec spin_axis;
    float spin;
} Motion;

typedef struct Object {
    char pad0[0x58];
    Motion *motion;
} Object;

typedef struct Hit {
    Vec normal;
} Hit;

extern float sqrtf(float);
extern float fabsf(float);
extern int rand(void);

static __inline__ float Dot(const Vec *a, const Vec *b)
{
    return (a->x * b->x + a->y * b->y) + a->z * b->z;
}

static __inline__ void Scale(Vec *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(Vec *v, const Vec *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void Cross(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int func_1505F0(Object *object, const void *point, const float *position, const Hit *hit)
{
    Motion *motion = object->motion;
    Vec *velocity = &motion->velocity;
    const Vec *normal = &hit->normal;
    Vec axis;
    float impulse = -Dot(normal, velocity);
    float speed;
    float axis_squared;

    if (impulse < 0.0f)
        return 0;
    if (0.7f <= normal->y && velocity->y < 0.0f &&
        (-0.040000003f <= velocity->y || impulse * 0.5f <= 0.040000003f) &&
        velocity->x * velocity->x + velocity->z * velocity->z < 0.16000001f)
        return 1;

    AddScaled(velocity, normal, impulse);
    Scale(velocity, 0.95f);
    Cross(&axis, normal, velocity);
    speed = sqrtf(Dot(velocity, velocity));
    axis_squared = Dot(&axis, &axis);
    if (1.0e-10f < axis_squared) {
        float random_axis;
        float deviate;
        float damping;

        Scale(&axis, 1.0f / sqrtf(axis_squared));
        random_axis = ((float)rand() * 4.656612873077393e-10f) * 1.6f - 0.8f;
        deviate = speed * random_axis;
        damping = 1.0f - fabsf(random_axis);
        Scale(velocity, damping);
        AddScaled(velocity, &axis, deviate);
        if (speed <= 0.01f || 0.62831855f <= fabsf(motion->spin)) {
            motion->spin *= 0.3f;
        } else {
            float factor = ((float)rand() * 4.656612873077393e-10f) * 1.4000001f + 0.3f;
            motion->spin *= factor;
            if ((float)rand() * 4.656612873077393e-10f < 0.3f)
                motion->spin = -motion->spin;
        }
        motion->spin_axis.x = axis.x;
        motion->spin_axis.y = axis.y;
        motion->spin_axis.z = axis.z;
    } else {
        motion->spin = 0.0f;
    }

    AddScaled(velocity, normal, impulse * 0.5f);
    return 1;
}
