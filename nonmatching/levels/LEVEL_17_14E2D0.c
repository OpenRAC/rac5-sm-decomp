/* USA LEVEL_17.REL:0x14E2D0. The collision result begins with its normal. */
typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct Motion {
    char pad00[8];
    Vector velocity;
    Vector tangent;
    char pad20[0xC];
    float spin;
} Motion;

typedef struct Object {
    char pad00[0x58];
    Motion *motion;
} Object;

typedef struct ProbePoint {
    float x, y, z, w;
} ProbePoint;

typedef struct Hit {
    Vector normal;
    unsigned short flags;
    char pad0E[18];
} Hit;

extern float sqrtf(float);
extern int rand(void);

static __inline__ float squared_length(Vector *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void add_scaled(Vector *v, Vector *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void scale_vector(Vector *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void cross(Vector *out, Vector *a, Vector *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int func_14E2D0(Object *object, ProbePoint *point, float *position, Hit *hit)
{
    Motion *motion = object->motion;
    Vector *velocity = &motion->velocity;
    Vector *normal = &hit->normal;
    Vector tangent;
    float vx = velocity->x;
    float vz = velocity->z;
    float inward = -(normal->x * vx + normal->y * velocity->y + normal->z * vz);
    float speed, tangent_sq;

    if (inward < 0.0f)
        return 0;
    if (normal->y >= 0.7f && velocity->y < 0.0f &&
        (velocity->y >= -0.040000003f || inward * 0.5f <= 0.040000003f) &&
        vx * vx + vz * vz < 0.16000001f)
        return 1;
    add_scaled(velocity, normal, inward);
    scale_vector(velocity, 0.95f);
    cross(&tangent, normal, velocity);
    speed = sqrtf(squared_length(velocity));
    tangent_sq = squared_length(&tangent);
    if (tangent_sq > 9.9999994e-11f) {
        float random_scale, tangent_speed;
        scale_vector(&tangent, 1.0f / sqrtf(tangent_sq));
        random_scale = (float)rand() * 4.656612873077393e-10f * 1.6f - 0.8f;
        tangent_speed = speed * random_scale;
        scale_vector(velocity, 1.0f - __builtin_fabsf(random_scale));
        add_scaled(velocity, &tangent, tangent_speed);
        if (speed > 0.01f && __builtin_fabsf(motion->spin) < 0.62831855f)
            motion->spin *= (float)rand() * 4.656612873077393e-10f * 1.4000001f + 0.3f;
        else
            motion->spin *= 0.3f;
        if ((float)rand() * 4.656612873077393e-10f < 0.3f)
            motion->spin = -motion->spin;
        motion->tangent = tangent;
    } else {
        motion->spin = 0.0f;
    }
    add_scaled(velocity, normal, inward * 0.5f);
    return 1;
}

/* USA linked trial with gnu-ee-trial and gnu-ee-trial (-quiet -O2 -G0).
 * 1176/1240 bytes and 301 differing words. First difference at +0x0.
 * Recover the time and spin lifetimes for the 0x2C field layout.
 */
