struct Vec3 {
    float x, y, z;
};

struct BasisVector {
    struct Vec3 xyz;
    float w;
};

struct AimState {
    char pad00[0x18];
    struct BasisVector yaw;
    char pad28[0x34];
    struct BasisVector pitch;
    char pad6C[0x34];
    struct Vec3 target;
    char padAC[0x64];
    unsigned char aiming;
};

struct Actor {
    char pad00[0x10];
    struct BasisVector side;
    struct BasisVector forward;
    struct BasisVector position;
    char pad40[0x18];
    struct AimState *aim;
};

extern struct Vec3 D_0022CB78;
extern struct Vec3 D_0022CB88;
extern struct Vec3 D_0022CBA8;

extern float sqrtf(float value);
extern float acosf(float value);
extern float tanf(float value);
extern float fmodf(float value, float period);
extern int func_014F20(const struct Vec3 *forward, const struct Vec3 *direction);
extern void func_1264F0(float angle, struct BasisVector *rotation,
                        const struct Vec3 *axis);
extern void func_1668E0(struct Actor *actor, struct Vec3 *point);

void func_166148(struct Actor *actor)
{
    struct AimState *aim = actor->aim;

    if (aim->aiming) {
        const struct Vec3 *side = &actor->side.xyz;
        const struct Vec3 *forward = &actor->forward.xyz;
        const struct Vec3 *position = &actor->position.xyz;
        const struct Vec3 *target = &aim->target;
        struct Vec3 direction;
        struct Vec3 point;
        float distance_squared;
        float dot;
        float yaw;
        float pitch;

        point.x = position->x + 2.97f * forward->x;
        point.y = position->y + 2.97f * forward->y;
        point.z = position->z + 2.97f * forward->z;
        point.x += -0.4f * side->x;
        point.y += -0.4f * side->y;
        point.z += -0.4f * side->z;

        direction.x = target->x - point.x;
        direction.z = target->z - point.z;
        distance_squared = direction.x * direction.x + direction.z * direction.z;
        if (!(distance_squared < 2.384185791015625e-7f)) {
            float inverse = 1.0f / sqrtf(distance_squared);
            direction.x *= inverse;
            direction.z *= inverse;
        }
        direction.y = 0.0f;
        dot = direction.x * forward->x + direction.z * forward->z;
        yaw = acosf(dot);
        if (!func_014F20(forward, &direction)) {
            yaw = -yaw;
        }
        if (dot >= 0.99f || dot <= -0.99f) {
            aim->yaw.xyz = D_0022CB78;
        } else {
            func_1264F0(yaw, &aim->yaw, &D_0022CB88);
        }

        func_1668E0(actor, &point);
        direction.x = target->x - point.x;
        direction.z = target->z - point.z;
        distance_squared = direction.x * direction.x + direction.z * direction.z;
        pitch = fmodf(tanf(__builtin_fabsf(point.y - target->y) /
                           sqrtf(distance_squared)), 6.283185307179586f);
        if (pitch < -3.141592653589793f) {
            pitch += 6.283185307179586f;
        } else if (pitch >= 3.141592653589793f) {
            pitch -= 6.283185307179586f;
        }
        func_1264F0(pitch, &aim->pitch, &D_0022CBA8);
    } else {
        aim->yaw.xyz = D_0022CB78;
        aim->pitch.xyz = D_0022CB78;
    }
}
