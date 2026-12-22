/* RAC5 role
 * Symbol: func_177560
 * Name: TurnTowardTarget
 * Kind: descriptive
 * Subsystem: Actors / Aiming
 * Confidence: high
 * Behavior: Drops the stored target when its flags contain 2 or 4 and
 *   returns when there is none. Otherwise it gets the target's point,
 *   normalizes the direction to it and compares it with the object's forward
 *   vector. When the cosine is between 0 and 0.99 the object's matrix is
 *   rotated by 4.5 degrees around the cross product of both vectors, and the
 *   position row is restored afterwards.
 * Evidence: func_122030 builds a rotation matrix from an axis and an angle,
 *   and func_123238 multiplies the object's matrix with it. The function does
 *   nothing for targets behind the object, as the original does.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x177560; one complete USA placement
 */

/* LEVEL_10.REL:0x177560 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Target {
    char pad_00[0x64];
    unsigned int flags_64;
} Target;

typedef struct State {
    char pad_00[4];
    Target *target_04;
} State;

typedef struct Object {
    char pad_00[0x20];
    Vec3 forward_20;
    float pad_2C;
    Vec4 position_30;
    char pad_40[0x58 - 0x40];
    State *state_58;
} Object;

typedef struct Matrix {
    float m[16];
} Matrix;

extern float sqrtf(float x);
extern void func_080DE0(Target *target, Vec3 *point, int part, int flags);
extern void func_122030(Matrix *out, Vec3 *axis, float angle);
extern void func_123238(Object *out, Object *local, Matrix *parent);

static __inline__ void DropDeadTarget(State *state)
{
    if (state->target_04->flags_64 & 6)
        state->target_04 = 0;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Copy(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void func_177560(Object *object)
{
    State *state = object->state_58;
    Vec3 direction;
    Vec3 axis;
    Matrix turn;
    float cosine;

    if (state->target_04 == 0)
        return;
    DropDeadTarget(state);
    if (state->target_04 == 0)
        return;
    func_080DE0(state->target_04, &direction, 0, 0);
    Subtract(&direction, &direction, (Vec3 *)&object->position_30);
    Normalize(&direction);
    cosine = Dot(&direction, &object->forward_20);
    if (cosine < 0.99f && cosine > 0.0f) {
        Vec4 position;

        Cross(&axis, &object->forward_20, &direction);
        func_122030(&turn, &axis, 0.078539819f);
        Copy(&position, &object->position_30);
        func_123238(object, object, &turn);
        Copy(&object->position_30, &position);
    }
}
