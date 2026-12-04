/* USA LEVEL_10:1A0020, measured with gnu-ee-trial-divpad.
 * Linked 840/848 bytes; 171 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the timing local and the basis vector order around the first division and the two square roots.
 */

/* USA LEVEL_10.REL:0x1A0020. Updates the actor transform from its cubic path. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char unknown_00[0x5C];
    Vec3 control[4];
    float duration;
} PathState;

typedef struct {
    Vec3 right;
    float unknown_0C;
    Vec3 up;
    float unknown_1C;
    Vec3 forward;
    float unknown_2C;
    Vec3 position;
    unsigned char unknown_3C[0x1C];
    PathState *path;
    unsigned char unknown_5C[0x14];
    float elapsed;
} Actor;

extern float sqrtf(float);

static __inline__ void scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void add_scaled(Vec3 *out, Vec3 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
}

static __inline__ void cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float length_squared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_1A0020(Actor *actor)
{
    PathState *path = actor->path;
    Vec3 position, delta;
    float raw = actor->elapsed / path->duration;
    float lower = 0.0f;
    float upper = 1.0f;
    float t = *(raw < lower ? &lower : upper < raw ? &upper : &raw);
    float u = 1.0f - t;
    float three_u = u * 3.0f;
    float first = (t * t) * t;
    float second = (three_u * t) * t;
    float third = (three_u * u) * t;
    float fourth = (u * u) * u;

    scale(&position, &path->control[0], first);
    add_scaled(&position, &path->control[1], second);
    add_scaled(&position, &path->control[2], third);
    add_scaled(&position, &path->control[3], fourth);
    delta.x = position.x - actor->position.x;
    delta.y = position.y - actor->position.y;
    delta.z = position.z - actor->position.z;
    scale(&actor->forward, &delta, 1.0f / sqrtf(length_squared(&delta)));
    cross(&actor->up, &actor->forward, &actor->right);
    scale(&actor->up, &actor->up, 1.0f / sqrtf(length_squared(&actor->up)));
    cross(&actor->right, &actor->up, &actor->forward);
    actor->position = position;
}
