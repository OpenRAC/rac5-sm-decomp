/* RAC5 role
 * Symbol: func_102D78
 * Name: UpdateHomingShot
 * Kind: inferred
 * Subsystem: Level 15 / Projectiles
 * Confidence: medium
 * Behavior: Moves an object for one frame. It moves an aim point further
 *   along a fixed direction, transforms it by the matrix D_002F3D98, and takes
 *   the direction from the object to that point as target. It then turns the
 *   forward axis toward the target, rebuilds the other axes, raises the speed
 *   up to a limit, moves the object along its forward axis, and rebuilds and
 *   scales the drawing matrix. When a flag is off or the time is over it marks
 *   the object inactive.
 * Evidence: func_0EABF0 transforms a point, func_0E5BB8 turns a direction
 *   toward a target, func_0EB9C8 builds the axes, func_0EC3A0 multiplies two
 *   transforms and func_0ECE10 scales one. That the object is a shot is
 *   inferred from the growing aim distance, the speed limit and the limited
 *   time; its class is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x103FB0
 */

/* LEVEL_15.REL:0x103FB0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x14];
    float speed_limit;
    float speed_step;
    char pad1C[0x28 - 0x1C];
    float aim_step;
    char pad2C[4];
    float trail_scale;
} Config;

typedef struct {
    char pad00[8];
    Vec3 aim;
    float aim_distance;
    float speed;
    float time_left;
    char pad20[0x60 - 0x20];
    Transform basis;
    Transform offset;
    Transform matrix;
    unsigned char effects;
    unsigned char flags;
    char padF2[0x21C - 0xF2];
    Vec3 target;
    float scale;
    char pad22C[4];
    int active;
    char pad234[4];
    float turn;
    Config *config;
    char pad240[0x454 - 0x240];
    float trail;
} Object;

extern Transform D_002F3D98;
extern float D_002ECF08;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EABF0(Vec3 *out, const Transform *transform, const Vec3 *v);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);
extern void func_0ECE10(int flags, Transform *transform, float x, float y, float z);

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f))
        Scale(out, v, 1.0f / sqrtf(squared));
}

static __inline__ void Orient(Transform *out, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&out->axis[0], &out->axis[1], forward, up, &out->axis[0]);
    Copy(&out->axis[2], forward);
}

void func_102D78(Object *object)
{
    Config *config = object->config;
    Transform *world = &D_002F3D98;
    Vec3 offset;
    Vec3 point;
    Vec3 delta;

    object->aim_distance += config->aim_step;
    Scale(&offset, &object->aim, object->aim_distance);
    func_0EABF0(&point, world, &offset);
    Subtract(&delta, &point, &object->matrix.position);
    Normalize(&object->target, &delta);
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, (0.33333334f * STEP), D_002ECF08);
    Orient(&object->basis, &object->basis.axis[2], &world->axis[1]);
    object->speed = Min(object->speed + config->speed_step, config->speed_limit);
    AddScaled(&object->basis.position, &object->basis.axis[2], object->speed);
    object->trail = object->speed * config->trail_scale;
    func_0EC3A0(&object->matrix, &object->offset, &object->basis);
    func_0ECE10(0, &object->matrix, object->scale, object->scale, object->scale);
    object->time_left -= 1.0f;
    if (!(object->flags & 2) || object->time_left < 0.0f) {
        object->active = 0;
        object->effects |= 1;
    }
}
