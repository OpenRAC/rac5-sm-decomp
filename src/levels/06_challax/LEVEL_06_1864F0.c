/* RAC5 role
 * Symbol: func_1864F0
 * Name: UpdateAttachedRotation
 * Kind: inferred
 * Subsystem: Moby classes / MedicBot
 * Confidence: medium
 * Behavior: Model hook of the bot. In mode 1 it sets the rotation of an
 *   attached part to the slope between two stored points. In mode 2 it turns
 *   the part by the angle between the facing of the bot and the direction to
 *   its target, with a sign from the side of the target; without a target it
 *   resets the rotation and the mode. In every other mode the rotation is the
 *   identity.
 * Evidence: MedicBot::activate stores the address of this body as a model
 *   hook. func_11A070 returns the angle between two vectors, func_014338 a
 *   side test, and func_1198C8 writes a rotation from an axis and an angle. In
 *   mode 2 the target is read again after the reset, so a missing target would
 *   still be used. Which part of the bot turns is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1864F0; one complete USA placement
 */

/* LEVEL_06.REL:0x1864F0 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct State {
    char pad_00[0x18];
    Vec4 rotation;
    char pad_28[0x40];
    Vec3 start;
    char pad_74[0x4C];
    Vec3 end;
    char pad_CC[0xE];
    unsigned char mode;
} State;

typedef struct Config {
    char pad_00[0x44];
    Object *target;
} Config;

struct Object {
    char pad_00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad_40[0x14];
    Config *config;
    State *data;
};

extern Vec4 D_00206D18;
extern Vec4 D_00206D28;
extern float sqrtf(float x);
extern float tanf(float x);
extern void func_1198C8(float *rotation, float angle, float *axis);
extern float func_11A070(const Vec4 *a, const Vec4 *b, int normalized);
extern int func_014338(float *forward, float *direction);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetIdentity(Vec4 *rotation)
{
    rotation->x = 0.0f;
    rotation->y = 0.0f;
    rotation->z = 0.0f;
    rotation->w = 1.0f;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(Vec4 *v)
{
    float squared = LengthSquared(v);

    if (!(squared < 2.3841858e-07f)) {
        float inverse = 1.0f / Sqrt(squared);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

void func_1864F0(Object *object)
{
    State *data = object->data;
    Config *config = object->config;
    Vec4 delta;
    float height;
    float length;
    float angle;

    if (data->mode == 1) {
        height = data->start.y - data->end.y;
        delta.x = data->end.x - data->start.x;
        delta.z = data->end.z - data->start.z;
        length = sqrtf(delta.x * delta.x + delta.z * delta.z);
        Scale(&delta, &object->forward, length);
        angle = tanf(height / length);
        func_1198C8(&data->rotation.x, angle, &D_00206D28.x);
    } else if (data->mode == 2) {
        if (config->target == 0) {
            data->mode = 0;
            SetIdentity(&data->rotation);
        }
        Sub(&delta, &config->target->position, &object->position);
        Normalize(&delta);
        angle = func_11A070(&delta, &object->forward, 1);
        if (!func_014338(&object->forward.x, &delta.x))
            angle = -angle;
        func_1198C8(&data->rotation.x, angle, &D_00206D18.x);
    } else {
        SetIdentity(&data->rotation);
    }
}
