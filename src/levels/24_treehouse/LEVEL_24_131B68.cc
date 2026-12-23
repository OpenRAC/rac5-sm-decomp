/* RAC5 role
 * Symbol: func_131B68
 * Name: UpdateActorShotsAndEffects
 * Kind: inferred
 * Subsystem: Enemy / Shots and effects
 * Confidence: medium
 * Behavior: Frame callback of an actor. When flag 8 of the actor is set it
 *   only runs func_133F10 and func_076D68. Otherwise, with a pending request,
 *   it takes the aim direction and, depending on the shot kind, creates two
 *   shots at the joints 7 and 8 or one shot beside joint 3 that points forward
 *   and toward the target height, changing the side each time. It clears the
 *   request after a shot. It then calls func_133160 when the hold value is 0
 *   and, while the effects are active, gives up to eight attached effects a
 *   matrix and an offset built from joint point 1.
 * Evidence: The initializer at LEVEL_01:0x1393F0 stores this address as the
 *   handler of the actor. func_077698 and func_077778 read a joint matrix and
 *   a joint point, func_136708 and func_1373C8 create objects from a direction
 *   and a position, and func_0DFF38 updates one effect. What the single modes
 *   and kinds stand for is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x131B68; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x131B68 */
// LEVEL_01:0x13C088 -- animation callback of an actor: fires pending shots from its joints and moves its attached effects.
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Matrix {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    float pad_3C;
};

struct Part {
    char pad_00[0x28];
    float height_28;
    char pad_2C[8];
};

struct Model {
    char pad_00[4];
    Part *parts_04;
};

struct Target {
    char pad_00[0x34];
    float y_34;
    char pad_38[8];
    Model *model_40;
    unsigned char part_44;
};

struct Placement {
    Vec3 offset;
    float pad_0C;
    Matrix *matrix;
};

struct Effect {
    char pad_00[0x30];
    Placement place_30;
};

struct State {
    char pad_00[0x38];
    Effect *effects_38[8];
    char pad_58[0x14];
    Target *target_6C;
    char pad_70[0x70];
    int mode_E0;
    char pad_E4[0xB];
    unsigned char active_EF;
    unsigned char side_F0;
    unsigned char kind_F1;
    char pad_F2[2];
    unsigned char pending_F4;
    unsigned char hold_F5;
    unsigned char flag_F6;
};

struct Actor {
    Matrix matrix_00;
    char pad_40[0x18];
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

extern "C" {
extern const float D_001EC260;
extern const Vec3 D_001EC268;
extern const Vec3 D_001EC278;

extern float sqrtf(float x);
extern void func_133F10(Actor *actor, int flag);
extern void func_076D68(Actor *actor, int notify);
extern int func_1339E0(Actor *actor, State *state, Vec3 *direction, float *distance);
extern float func_077698(Actor *actor, Matrix *out, int joint);
extern void *func_1373C8(const Vec3 *direction, const Vec3 *at, State *owner);
extern void *func_136708(Vec3 *direction, Vec3 *at, Actor *owner);
extern void func_133160(Actor *actor, State *state);
extern void func_077778(Actor *actor, Vec3 *point, int joint);
extern void func_0DFF38(Effect *effect);
}

inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (!(square < 0.00000023841858f)) {
        inverse = 1.0f / Sqrt(square);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

inline float GetHeight(const Target *target)
{
    return target->model_40->parts_04[target->part_44].height_28;
}

inline void Place(Effect *effect, Matrix *matrix, const Vec3 *offset)
{
    Placement *place = &effect->place_30;

    place->matrix = matrix;
    Copy(&place->offset, offset);
}

inline void MoveEffects(Actor *actor, State *state)
{
    Vec3 point;
    Matrix matrix;
    Vec3 offset;
    unsigned int i;

    func_077778(actor, &point, 1);
    AddScaled(&matrix.pos, &point, &actor->matrix_00.forward, D_001EC260);
    Copy(&matrix.right, &actor->matrix_00.right);
    Copy(&matrix.up, &actor->matrix_00.up);
    Copy(&matrix.forward, &actor->matrix_00.forward);
    Scale(&offset, &D_001EC268, -0.2f);
    for (i = 0; i < 8; i++) {
        Effect *effect = state->effects_38[i];

        if (effect != 0) {
            Place(effect, &matrix, &offset);
            func_0DFF38(effect);
        }
    }
}

extern "C" void func_131B68(Actor *actor)
{
    State *state = actor->state_58;

    if (actor->flags_64 & 8) {
        func_133F10(actor, state->flag_F6 != 0);
        func_076D68(actor, 1);
        return;
    }
    if (state->pending_F4) {
        Vec3 aim;
        Vec3 from;
        Matrix joint;
        Vec3 direction;

        func_1339E0(actor, state, &aim, 0);
        if (state->mode_E0 != 1) {
            state->pending_F4 = 1;
        } else if (state->kind_F1 >= 2) {
            if (state->target_6C != 0) {
                func_077698(actor, &joint, 7);
                func_1373C8(&aim, &joint.pos, state);
                func_077698(actor, &joint, 8);
                func_1373C8(&aim, &joint.pos, state);
                state->pending_F4 = 0;
            }
        } else if (state->kind_F1 == 1) {
            Target *target;
            float side;

            func_077698(actor, &joint, 3);
            AddScaled(&from, &joint.pos, &joint.right, D_001EC278.z);
            side = D_001EC278.x;
            if (state->side_F0 == 0)
                side = -side;
            AddScaled(&from, &from, &joint.up, side);
            AddScaled(&from, &from, &joint.forward, D_001EC278.y);
            target = state->target_6C;
            direction.x = joint.right.x;
            direction.z = joint.right.z;
            direction.y = (GetHeight(target) + target->y_34 - joint.pos.y) * 0.5f;
            Normalize(&direction);
            func_136708(&direction, &from, actor);
            state->pending_F4 = 0;
            state->side_F0 = !state->side_F0;
        }
    }
    if (state->hold_F5 == 0)
        func_133160(actor, state);
    if (state->active_EF)
        MoveEffects(actor, state);
}
