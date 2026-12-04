/* Rykan V, gnu-ee-trial-divpad: 1188/1248 bytes, first difference +0x0.
 * Resolve the frame layout and point interpolation lifetimes before testing the normalization code.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float value[4];
} PathPoint;

typedef struct Object Object;

typedef struct {
    unsigned char pad00[4];
    PathPoint *points;
} PointList;

typedef struct {
    unsigned char pad00[8];
    Object *target;
    unsigned char pad0c[0x10];
    PointList *path;
    unsigned char pad20[0x2c];
    float time;
    unsigned char pad50[0x0d];
    unsigned char index;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    unsigned char pad40[0x14];
    State *state;
};

extern Vec4 D_0022CE08;

static __inline__ float interpolate(const PathPoint *point, unsigned int axis, float time)
{
    const float *b = point->value;
    float previous;
    if (time <= 0.0001f)
        return point[-1].value[axis];
    if (0.999f <= time)
        return b[axis];
    previous = point[-1].value[axis];
    return (b[axis] - previous) * (time * time * -2.0f * time + time * time * 3.0f) + previous;
}

static __inline__ void normalize(Vec4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-7f)) {
        float scale = 1.0f / __builtin_sqrtf(squared);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

int func_166620(Object *object)
{
    State *state = object->state;
    Vec4 forward;
    PathPoint *point = &state->path->points[state->index];
    float time = state->time;

    forward.x = state->target->position.x;
    forward.y = state->target->position.y;
    forward.z = state->target->position.z;

    object->position.x = interpolate(point, 0, time);
    object->position.y = interpolate(point, 1, time);
    object->position.z = interpolate(point, 2, time);

    forward.x -= object->position.x;
    forward.y -= object->position.y;
    forward.z -= object->position.z;
    normalize(&forward);
    object->forward.x = forward.x;
    object->forward.y = forward.y;
    object->forward.z = forward.z;

    object->right.x = D_0022CE08.y * forward.z - D_0022CE08.z * forward.y;
    object->right.y = D_0022CE08.z * object->forward.x - D_0022CE08.x * object->forward.z;
    object->right.z = D_0022CE08.x * object->forward.y - D_0022CE08.y * object->forward.x;
    normalize(&object->right);

    object->up.x = object->forward.y * object->right.z - object->forward.z * object->right.y;
    object->up.y = object->forward.z * object->right.x - object->forward.x * object->right.z;
    object->up.z = object->forward.x * object->right.y - object->forward.y * object->right.x;
    normalize(&object->up);

    state->time += 0.010000000707805157f;
    return 1.0f < state->time;
}
