/* USA LEVEL_16:0x164968. Move the object or build its impact frame when the timer expires.
 *
 * The divpad build differs at the entry stack frame. Revisit the lifetimes of
 * the two caller-owned positions and the impact frame, then verify both
 * sqrtf relocations.
 * The divpad link emits 716 of 780 bytes, with 165 differing words from +0x0.
 */
typedef struct Vec {
    float x, y, z, w;
} Vec;

typedef struct Frame {
    Vec right, up, back, position;
} Frame;

typedef struct State {
    char pad0[0xC];
    float duration;
} State;

typedef struct Object {
    Vec velocity;
    char pad10[0x20];
    Vec position;
    char pad40[0x18];
    State *state;
    char pad5C[0x14];
    float timer;
} Object;

extern Vec D_001CCD48;
extern float sqrtf(float);
extern void func_165128(Object *object, Frame *frame);
extern void func_165248(Object *object, const Vec *start, const Vec *end);

static __inline__ void Normalize(Vec *v)
{
    float length_squared = (v->x * v->x + v->y * v->y) + v->z * v->z;

    if (!(length_squared < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length_squared);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

void func_164968(Object *object, float step)
{
    Frame frame;

    object->timer += step;
    if (object->state->duration <= object->timer) {
        frame.back.x = -object->velocity.x;
        frame.back.y = -object->velocity.y;
        frame.back.z = -object->velocity.z;
        frame.position.x = object->position.x;
        frame.position.y = object->position.y;
        frame.position.z = object->position.z;
        frame.position.w = object->position.w;
        Normalize(&frame.back);
        Cross(&frame.right, &D_001CCD48, &frame.back);
        Normalize(&frame.right);
        Cross(&frame.up, &frame.back, &frame.right);
        func_165128(object, &frame);
    } else {
        Vec before, after;
        float distance = step * 40.0f;

        before.x = object->position.x;
        before.y = object->position.y;
        before.z = object->position.z;
        before.w = object->position.w;
        object->position.x += object->velocity.x * distance;
        object->position.y += object->velocity.y * distance;
        object->position.z += object->velocity.z * distance;
        after.x = object->position.x;
        after.y = object->position.y;
        after.z = object->position.z;
        after.w = object->position.w;
        func_165248(object, &before, &after);
    }
}
