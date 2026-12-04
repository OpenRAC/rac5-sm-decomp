/* USA LEVEL_10:1A6E30, measured with pinned.
 * Linked 1000/1004 bytes; 240 differing words at fixed offsets, first word at +0xC.
 * Reopen with a measured source form for the delta and atan2f scheduling that preserves both named math imports.
 */

/* USA LEVEL_10.REL:0x1A6E30. Aims the actor from a linked transform toward the camera target. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Axis;

typedef struct {
    Axis right, up, forward, position;
} Transform;

typedef struct {
    Transform *anchor;
    unsigned char unknown_04[0x80];
    float heading;
    unsigned char unknown_88[4];
    float height;
} State;

typedef struct {
    Transform transform;
    unsigned char unknown_40[0x18];
    State *state;
} Actor;

typedef struct {
    float cell[9];
} Rotation;

extern char *func_019968(void);
extern float atan2f(float, float);
extern float sqrtf(float);
extern Vec3 D_00220E28;
extern void func_122328(Rotation *, float);
extern void func_123AF8(Vec3 *, float *, Vec3 *);

static __inline__ void copy_axis(Axis *out, const Axis *axis)
{
    out->xyz.x = axis->xyz.x;
    out->xyz.y = axis->xyz.y;
    out->xyz.z = axis->xyz.z;
    out->w = axis->w;
}

static __inline__ float normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (squared < 2.3841858e-7f)
        return 0.0f;
    length = sqrtf(squared);
    scale = 1.0f / length;
    v->x *= scale;
    v->z *= scale;
    v->y *= scale;
    return length;
}

void func_1A6E30(Actor *actor, int direction)
{
    State *state = actor->state;
    Transform *anchor = state->anchor;
    Vec3 *position = &actor->transform.position.xyz;
    Vec3 delta;
    Vec3 *target;
    Rotation rotation;
    float desired, distance, old, turn;
    const float pi = 3.1415927f;
    const float revolution = 6.2831855f;
    const float dead_zone = 0.34906587f;

    if (anchor != 0) {
        copy_axis(&actor->transform.forward, &anchor->forward);
        copy_axis(&actor->transform.right, &anchor->right);
        copy_axis(&actor->transform.up, &anchor->up);
        copy_axis(&actor->transform.position, &anchor->position);
    }

    target = (Vec3 *)func_019968();
    delta.x = target->x - position->x;
    delta.y = target->y - position->y;
    delta.z = target->z - position->z;
    desired = atan2f(delta.x, delta.z);
    distance = normalize(&delta);

    if (direction == 0) {
        state->heading = desired;
    } else {
        old = state->heading;
        if (pi < old) {
            state->heading = desired;
        } else {
            turn = desired - old;
            if (turn < -pi)
                turn += revolution;
            else if (pi < turn)
                turn -= revolution;

            if (direction == 1 && turn > 0.0f)
                turn = dead_zone < turn ? turn - dead_zone : 0.0f;
            else if (direction == 2 && turn < 0.0f)
                turn = turn < -dead_zone ? turn + dead_zone : 0.0f;

            turn = old + turn;
            state->heading = turn;
            if (turn < -pi)
                state->heading = turn + revolution;
            else if (pi < turn)
                state->heading = turn - revolution;
        }
    }

    func_122328(&rotation, state->heading);
    delta.x = distance * D_00220E28.x;
    delta.z = distance * D_00220E28.z;
    delta.y = distance * D_00220E28.y;
    func_123AF8(&delta, rotation.cell, &delta);
    position->x += delta.x;
    position->y += delta.y;
    position->z += delta.z;
    position->y = state->height;
}
