/* RAC5 role
 * Symbol: func_1885E0
 * Name: UpdateDebrisPiece
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Advances one piece of debris by a frame and returns 1, or tears
 *   it down with func_06F940 and returns 0 when its life runs out or its
 *   height falls below -120. Near the end of its life it sets a flag and
 *   writes a fading alpha into its color. While it is not at rest it spins its
 *   matrix around the stored axis, applies gravity and velocity with the frame
 *   time D_001E0630, and every other frame runs the collision test
 *   func_188E40, after which it renormalizes the matrix axes and applies the
 *   scale again when it is not 1.
 * Evidence: func_188E40 traces the motion through a world test and may set
 *   the rest byte at 0x45; func_1038C0 builds the rotation and func_1040F8
 *   multiplies matrices. The owner of the parameter block is not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1885E0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1885E0 */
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

static __inline__ void add_scaled(Vec *v, const Vec *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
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

extern void func_06F940(Object *, int);
extern void func_1038C0(void *, float *, float);
extern void func_1040F8(float *, float *, float *);
extern void func_188E40(Object *, ProjectileMotion *, float *);
extern float D_001E0630[1];

int func_1885E0(float scale, Object *object, ProjectileMotion *motion, float *parameters)
{
    float life = object->life - motion->life_step;
    Matrix *matrix = &object->matrix;

    object->life = life;
    if (life <= 0.0f || matrix->position.y < -120.0f) {
        func_06F940(object, 1);
        return 0;
    }
    if (life < parameters[1]) {
        object->flags |= 0x08000000;
        object->color = ((unsigned int)(int)(life * 255.0f / parameters[1]) << 24) | 0x00FFFFFF;
    }
    if (!object->hit) {
        if (__builtin_fabsf(motion->angle) > 0.0001f) {
            float rotation[12];

            func_1038C0(rotation, &motion->axis.x, motion->angle);
            func_1040F8(
                (float *)matrix, (float *)matrix, rotation);
        }
        motion->velocity.y -= parameters[2] * D_001E0630[0];
        add_scaled(&matrix->position, &motion->velocity, D_001E0630[0]);
        if (motion->collision_count <= 0) {
            func_188E40(object, motion, parameters);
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
