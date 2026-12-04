/* USA LEVEL_01:05D128. This actor hook forwards the owner update
 * before applying three damped angular offsets to the owner's target.

 * Pinned link pending. Check substep conversion and spring live ranges before comparing poses.
 */
typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    float angle;
    float pad_04;
    float velocity;
    float stiffness;
    float damping;
    float max_velocity;
} Spring;

typedef struct {
    char pad_00[0x50];
    float magnitude;
    char pad_54[0x14];
    float default_pitch;
    char pad_6C[0x2C];
    Spring positive;
    Spring negative;
    Spring pitch;
} Update;

typedef struct {
    char pad_00[0x108];
    unsigned short kind;
    char pad_10A[0x106];
    float direction[3];
    char pad_21C[0x150];
    int mode;
    char pad_370[0x30];
    Quat rotation;
    char pad_3B0[0x1EC];
    void *actor;
} Target;

typedef struct {
    char pad_00[0xE4];
    Target *target;
} Owner;

typedef struct {
    char pad_00[0x48];
    Owner *owner;
} Obj;

extern Update D_00238F78;
extern float D_0020EA78;
extern float D_001EF29C;
extern float D_00217E98[3];
extern float D_00217EA8[3];
extern float D_00217E88[3];
extern void func_039E08(Obj *obj);
extern void func_1230E8(Quat *out, float *axis, float angle);
extern void func_122C60(Quat *out, Quat *left, Quat *right);
extern float sqrtf(float value);
extern float atan2f(float y, float x);

static __inline__ void advance_spring(Spring *spring, float goal)
{
    int steps;
    float stiffness;
    float damping;
    float limit;

    steps = (int)(D_001EF29C * 59.998802185058594f);
    if (steps < 2) {
        steps = 2;
    }
    stiffness = spring->stiffness;
    damping = spring->damping;
    limit = spring->max_velocity;
    do {
        spring->velocity = (goal - spring->angle) * stiffness
                         - spring->velocity * damping;
        if (limit < spring->velocity) {
            spring->velocity = limit;
        } else if (spring->velocity < -limit) {
            spring->velocity = -limit;
        }
        spring->angle += spring->velocity;
    } while (--steps != 0);
}

void func_05D128(Obj *obj)
{
    Target *target;
    Update *update;
    Quat offset;
    float positive;
    float negative;
    float pitch;
    float length_squared;
    float inverse;

    func_039E08(obj);
    target = obj->owner->target;
    if (target == 0 || target->actor == 0) {
        return;
    }

    update = &D_00238F78;
    positive = (update->magnitude <= 0.0f ? D_0020EA78 : 15.0f)
             * update->magnitude;
    negative = update->magnitude * -30.0f;
    if (target->kind != 3) {
        length_squared = target->direction[0] * target->direction[0]
                       + target->direction[2] * target->direction[2];
        pitch = atan2f(target->direction[1], __builtin_sqrtf(length_squared)) * 1.5f;
        positive *= 0.75f;
        negative *= 0.75f;
    } else {
        pitch = update->default_pitch * 1.5f;
    }
    if (target->mode != 0x14) {
        positive = 0.0f;
        negative = 0.0f;
        pitch = 0.0f;
    }

    advance_spring(&update->positive, positive);
    advance_spring(&update->negative, negative);
    advance_spring(&update->pitch, pitch);
    func_1230E8(&target->rotation, D_00217E98, update->positive.angle);
    func_1230E8(&offset, D_00217EA8, update->pitch.angle);
    func_122C60(&target->rotation, &target->rotation, &offset);
    func_1230E8(&offset, D_00217E88, update->negative.angle);
    func_122C60(&target->rotation, &target->rotation, &offset);

    length_squared = target->rotation.x * target->rotation.x
                   + target->rotation.y * target->rotation.y
                   + target->rotation.z * target->rotation.z
                   + target->rotation.w * target->rotation.w;
    if (0.0001f < __builtin_fabsf(length_squared)) {
        inverse = 1.0f / __builtin_sqrtf(length_squared);
        target->rotation.x = target->rotation.x * inverse;
        target->rotation.y = target->rotation.y * inverse;
        target->rotation.z = target->rotation.z * inverse;
        target->rotation.w = target->rotation.w * inverse;
    }
}
