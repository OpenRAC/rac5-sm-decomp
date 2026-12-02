/* USA LEVEL_16.REL:0x177990. */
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

typedef struct CameraKey {
    Vec position;
    float w;
} CameraKey;

typedef struct KeyTrack {
    char pad00[4];
    CameraKey *keys;
} KeyTrack;

typedef struct CameraState {
    char pad00[0x10];
    const KeyTrack *eye;
    const KeyTrack *target;
    char pad18[0xD];
    unsigned char next_key;
    char pad26[2];
    float fraction;
} CameraState;

typedef struct Object {
    Matrix transform;
    char pad40[0x14];
    CameraState *path;
} Object;

extern Vec D_001CCD48;

static __inline__ float interpolate(const float *start, const float *end, float t)
{
    float factor;

    if (t <= 0.0001f)
        return *start;
    if (t >= 0.999f)
        return *end;
    factor = t * t * -2.0f * t + t * t * 3.0f;
    return (*end - *start) * factor + *start;
}

int func_177990(Object *object)
{
    Matrix *matrix = &object->transform;
    CameraState *path = object->path;
    float t = path->fraction;
    const CameraKey *key = &path->target->keys[path->next_key];
    Vec forward;

    forward.x = interpolate(&key[-1].position.x, &key->position.x, t);
    forward.y = interpolate(&key[-1].position.y, &key->position.y, t);
    forward.z = interpolate(&key[-1].position.z, &key->position.z, t);
    t = path->fraction;
    key = &path->eye->keys[path->next_key];
    matrix->position.x = interpolate(&key[-1].position.x, &key->position.x, t);
    matrix->position.y = interpolate(&key[-1].position.y, &key->position.y, t);
    matrix->position.z = interpolate(&key[-1].position.z, &key->position.z, t);
    forward.x -= matrix->position.x;
    forward.y -= matrix->position.y;
    forward.z -= matrix->position.z;
    normalize(&forward);
    matrix->forward.x = forward.x;
    matrix->forward.y = forward.y;
    matrix->forward.z = forward.z;
    cross(&matrix->right, &D_001CCD48, &matrix->forward);
    normalize(&matrix->right);
    cross(&matrix->up, &matrix->forward, &matrix->right);
    path->fraction += 0.016666668f;
    return path->fraction > 1.0f;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1448/1488 bytes and 365 differing words. First difference at +0x0.
 * Recover the basis vector aggregate and interpolation spill lifetimes.
 */
