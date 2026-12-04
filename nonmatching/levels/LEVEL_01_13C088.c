/*
 * USA LEVEL_01:0x13C088. Installed by the actor initializer at 0x1393F0.
 *
 * The GNU EE divpad route links 992 bytes against a 1012-byte retail body.
 * The first difference in LEVEL_01 is the restore branch at +0x44. Try
 * taking the side-offset address after the joint lookup, then measure
 * direction normalization and fade scheduling.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct MatrixAxis {
    Vec3 xyz;
    float w;
} MatrixAxis;

typedef struct Matrix {
    MatrixAxis right, up, forward, position;
} Matrix;

typedef struct TargetEntry {
    char pad_00[0x28];
    float height;
    char pad_2C[8];
} TargetEntry;

typedef struct TargetTable {
    char pad_00[4];
    TargetEntry *entries;
} TargetTable;

typedef struct Target {
    char pad_00[0x34];
    float height;
    char pad_38[8];
    TargetTable *table;
    unsigned char entry;
} Target;

typedef struct FadeEffect {
    char pad_00[0x30];
    Vec3 offset;
    char pad_3C[4];
    Matrix *transform;
} FadeEffect;

typedef struct ActorState {
    char pad_00[0x38];
    FadeEffect *effects[8];
    char pad_58[0x14];
    Target *target;
    char pad_70[0x70];
    int mode;
    char pad_E4[0x0B];
    unsigned char effects_active;
    unsigned char side;
    unsigned char emission;
    unsigned char pad_F2[2];
    unsigned char pending;
    unsigned char probe_timer;
    unsigned char burst_flag;
} ActorState;

typedef struct Actor {
    Matrix transform;
    char pad_40[0x18];
    ActorState *state;
    char pad_5C[8];
    unsigned int flags;
} Actor;

extern const float D_0021B5D0;
extern const Vec3 D_0021B5D8;
extern const Vec3 D_0021B5E8;

extern void func_13E430(Actor *actor, int flag);
extern void func_07C670(Actor *actor, int notify);
extern int func_13DF00(Actor *actor, ActorState *state, Vec3 *point, float *distance);
extern float func_07CFB8(Actor *actor, Matrix *transform, int joint);
extern void func_1418E8(const Vec3 *point, const Vec3 *origin, ActorState *state);
extern void func_140C28(const Vec3 *direction, const Vec3 *origin, Actor *actor);
extern void func_13D680(Actor *actor, ActorState *state);
extern void func_07D098(Actor *actor, Vec3 *point, int joint);
extern void func_0E8C08(FadeEffect *effect);
extern float sqrtf(float);

void func_13C088(Actor *actor)
{
    ActorState *state = actor->state;
    Vec3 point;

    if (actor->flags & 8) {
        func_13E430(actor, state->burst_flag != 0);
        func_07C670(actor, 1);
        return;
    }

    if (state->pending) {
        Vec3 origin;
        Matrix joint;
        Vec3 direction;

        func_13DF00(actor, state, &point, 0);
        if (state->mode != 1) {
            state->pending = 1;
        } else if (state->emission >= 2) {
            if (state->target) {
                func_07CFB8(actor, &joint, 7);
                func_1418E8(&point, &joint.position.xyz, state);
                func_07CFB8(actor, &joint, 8);
                func_1418E8(&point, &joint.position.xyz, state);
                state->pending = 0;
            }
        } else if (state->emission == 1) {
            Target *target;
            const Vec3 *offset = &D_0021B5E8;
            float side_offset;
            float axis_x, axis_z, len2, inv_length;

            func_07CFB8(actor, &joint, 3);
            axis_x = joint.right.xyz.x;
            axis_z = joint.right.xyz.z;
            origin.x = joint.position.xyz.x + axis_x * offset->z;
            origin.y = joint.position.xyz.y + joint.right.xyz.y * offset->z;
            origin.z = joint.position.xyz.z + axis_z * offset->z;

            side_offset = offset->x;
            if (state->side == 0)
                side_offset = -side_offset;
            origin.x += joint.up.xyz.x * side_offset;
            origin.y += joint.up.xyz.y * side_offset;
            origin.z += joint.up.xyz.z * side_offset;
            origin.x += joint.forward.xyz.x * offset->y;
            origin.y += joint.forward.xyz.y * offset->y;
            origin.z += joint.forward.xyz.z * offset->y;

            target = state->target;
            direction.x = axis_x;
            direction.z = axis_z;
            direction.y = (target->table->entries[target->entry].height
                           + target->height - joint.position.xyz.y) * 0.5f;
            len2 = axis_x * axis_x + direction.y * direction.y + axis_z * axis_z;
            if (!(len2 < 2.384185791015625e-07f)) {
                inv_length = 1.0f / sqrtf(len2);
                direction.x *= inv_length;
                direction.y *= inv_length;
                direction.z *= inv_length;
            }
            func_140C28(&direction, &origin, actor);
            state->pending = 0;
            state->side = state->side == 0;
        }
    }

    if (state->probe_timer == 0)
        func_13D680(actor, state);

    if (state->effects_active) {
        Matrix transform;
        Vec3 displacement;
        unsigned int i;

        func_07D098(actor, &point, 1);
        transform.position.xyz.x = point.x + actor->transform.forward.xyz.x * D_0021B5D0;
        transform.position.xyz.y = point.y + actor->transform.forward.xyz.y * D_0021B5D0;
        transform.position.xyz.z = point.z + actor->transform.forward.xyz.z * D_0021B5D0;

        transform.right.xyz.x = actor->transform.right.xyz.x;
        transform.right.xyz.y = actor->transform.right.xyz.y;
        transform.right.xyz.z = actor->transform.right.xyz.z;
        transform.up.xyz.x = actor->transform.up.xyz.x;
        transform.up.xyz.y = actor->transform.up.xyz.y;
        transform.up.xyz.z = actor->transform.up.xyz.z;
        transform.forward.xyz.x = actor->transform.forward.xyz.x;
        transform.forward.xyz.y = actor->transform.forward.xyz.y;
        transform.forward.xyz.z = actor->transform.forward.xyz.z;

        displacement.x = D_0021B5D8.x * -0.2f;
        displacement.y = D_0021B5D8.y * -0.2f;
        displacement.z = D_0021B5D8.z * -0.2f;
        for (i = 0; i < 8; i++) {
            FadeEffect *effect = state->effects[i];

            if (effect) {
                effect->transform = &transform;
                effect->offset.x = displacement.x;
                effect->offset.y = displacement.y;
                effect->offset.z = displacement.z;
                func_0E8C08(effect);
            }
        }
    }
}
