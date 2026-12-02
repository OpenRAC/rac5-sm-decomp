/* USA LEVEL_16.REL:0x1885E0. */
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

    if (!(len_sq < 2.3841858e-7f))
        scale_vec(v, 1.0f / sqrtf(len_sq));
}

static __inline__ void cross(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

typedef struct Object {
    Matrix matrix;
    char pad40[5];
    unsigned char hit;
    char pad46[0x64 - 0x46];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float life;
} Object;

typedef struct ProjectileMotion {
    Vec velocity;
    float life_step;
    Vec axis;
    float angle;
    signed char collision_count;
} ProjectileMotion;

extern void func_06F940(Object *);
extern void func_1038C0(void *, float *, float);
extern void func_1040F8(float *, float *, float *);
extern void func_188E40(Object *, int, float *);
extern float D_001E0630;

int func_1885E0(float scale, Object *object, ProjectileMotion *motion, float *parameters)
{
    float life = object->life - motion->life_step;
    Matrix *matrix = &object->matrix;

    object->life = life;
    if (life <= 0.0f || matrix->position.y < -120.0f) {
        func_06F940(object);
        return 0;
    }
    if (life < parameters[1]) {
        object->flags |= 0x08000000;
        object->color = ((unsigned int)(int)(life * 255.0f / parameters[1]) << 24) | 0x00FFFFFF;
    }
    if (!object->hit) {
        float step;

        if (__builtin_fabsf(motion->angle) > 0.0001f) {
            float rotation[12];

            func_1038C0(rotation, &motion->axis.x, motion->angle);
            func_1040F8(
                (float *)matrix, (float *)matrix, rotation);
        }
        motion->velocity.y -= parameters[2] * D_001E0630;
        step = D_001E0630;
        matrix->position.x += motion->velocity.x * step;
        matrix->position.y += motion->velocity.y * step;
        matrix->position.z += motion->velocity.z * step;
        if (motion->collision_count <= 0) {
            func_188E40(object, (int)motion, parameters);
            motion->collision_count = 1;
            normalize(&matrix->forward);
            normalize(&matrix->up);
            cross(&matrix->right, &matrix->up, &matrix->forward);
            if (scale != 1.0f) {
                scale_vec(&matrix->forward, scale);
                scale_vec(&matrix->up, scale);
                scale_vec(&matrix->right, scale);
            }
        }
        --motion->collision_count;
    }
    return 1;
}

/* USA linked trial with gnu-ee-trial-divpad and gnu-ee-trial (-quiet -O2 -G0).
 * 976/976 bytes and 66 differing words. First difference at +0x64.
 * Resolve the release call contract and recover the two frame-step loads around the Y velocity update.
 */
