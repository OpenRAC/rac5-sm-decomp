/* USA LEVEL_07.REL 0x17F0C8.
 * Profile pinned linked 868/872 bytes.
 * 192 differing words, starting at +0x18.
 * Next trial. Recover the lifetime of the saved endpoint vectors and the in-place
 * basis aliases from the caller/allocation path before changing the path
 * iteration.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 point;
    float w;
} PathPoint;

typedef struct {
    char pad04[4];
    PathPoint *points;
    char pad14[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    char pad1C[0x18];
    unsigned char reversed;
} PathConfig;

typedef struct {
    char pad10[0x10];
    Vec3 offset;
    float progress;
    char pad2C[0xC];
    float velocity;
    Vec3 anchor;
    char pad64[0x28];
    unsigned char index;
} PathState;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    char pad54[0x24];
    PathConfig *config;
    PathState *state;
} Actor;

extern Vec3 D_0022CB78;
extern Vec3 D_0022CB88;
extern float sqrtf(float);

static inline void copy_point(Vec3 *out, const Vec3 *point)
{
    out->x = point->x;
    out->y = point->y;
    out->z = point->z;
}

static inline void subtract_point(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float squared_length(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void normalize(Vec3 *v, float length2)
{
    if (!(length2 < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(length2);
        v->x *= inverse;
        v->z *= inverse;
        v->y *= inverse;
    }
}

void func_17F0C8(Actor *actor, Vec3 *direction, float *factor)
{
    PathConfig *config = actor->config;
    PathState *state = actor->state;
    Path *path = config->path;
    Vec3 *forward = &actor->forward;
    Vec3 *right = &actor->right;
    Vec3 *up = &actor->up;
    float x, y, z;

    if (config->reversed) {
        state->index = (unsigned char)path->count - 1;
        copy_point(&state->anchor, &path->points[path->count - 1].point);
        subtract_point(direction, &path->points[path->count - 2].point, &state->anchor);
        *factor = 1.0f;
    } else {
        state->index = 0;
        copy_point(&state->anchor, &path->points[0].point);
        subtract_point(direction, &path->points[1].point, &state->anchor);
        *factor = 0.0f;
    }

    normalize(direction, squared_length(direction));
    copy_point(forward, direction);

    right->x = x = D_0022CB88.y * forward->z - D_0022CB88.z * forward->y;
    right->y = y = D_0022CB88.z * forward->x - D_0022CB88.x * forward->z;
    z = D_0022CB88.x * forward->y - D_0022CB88.y * forward->x;
    actor->right_w = 0.0f;
    right->z = z;
    normalize(right, x * x + y * y + z * z);

    up->x = forward->y * right->z - forward->z * right->y;
    up->y = forward->z * right->x - forward->x * right->z;
    up->z = forward->x * right->y - forward->y * right->x;
    actor->up_w = 0.0f;
    copy_point(&state->offset, &D_0022CB78);
    state->velocity = 0.0f;
    state->progress = 0.0f;
}
