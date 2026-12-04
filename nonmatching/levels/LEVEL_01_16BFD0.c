/*
 * USA LEVEL_01:0x16BFD0. Applies one of two recipes to nearby objects with
 * a response callback. The radius arrives in the floating-point argument bank.
 *
 * The LEVEL_01 trial links 540 of 712 bytes. The first difference is +0x00.
 * Recover the source of the retail stack center calculation and the per-mode
 * dispatch before changing this reconstruction.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef int (*Response)(float strength, Object *target, int kind, int flags,
                        const Vec3 *origin, const Vec3 *direction, Object *source);

typedef struct {
    unsigned char pad00[0x20];
    Response respond;
} Class;

struct Object {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3C[4];
    Class *type;
};

typedef struct {
    int weightMode;
    float strength;
    int kind;
    int flags;
} Recipe;

extern const Recipe D_00218D58[];
extern float sqrtf(float value);
extern unsigned int func_01C3E8(Object **out, int limit, Vec3 *center, int filter,
                               int kind, float radius, int mask, int sorted);

static __inline__ void applyRecipe(Object *target, Object *source,
                                    const Vec3 *direction, const Recipe *recipe)
{
    Response respond = target->type->respond;
    if (respond != 0) {
        float strength = recipe->strength;
        if (recipe->weightMode == 2) {
            strength *= 0.5f;
        }
        respond(strength, target, recipe->kind, recipe->flags,
                &source->position, direction, source);
    }
}

void func_16BFD0(Object *source, int mode, float radius)
{
    Object *nearby[16];
    unsigned int i, count;

    count = func_01C3E8(nearby, 16, &source->position, 0x469, 1, radius, 0x36, 1);

    for (i = 0; i < count; i++) {
        Object *target = nearby[i];
        if (target != 0 && target->type != 0 && target->type->respond != 0) {
            Vec3 direction;
            float lengthSquared;

            direction.x = target->position.x - source->position.x;
            direction.y = target->position.y - source->position.y;
            direction.z = target->position.z - source->position.z;
            lengthSquared = direction.x * direction.x + direction.y * direction.y
                            + direction.z * direction.z;
            if (!(lengthSquared < 2.384185791015625e-7f)) {
                float inverse = 1.0f / sqrtf(lengthSquared);
                direction.x *= inverse;
                direction.y *= inverse;
                direction.z *= inverse;
            }

            if (mode == 0) {
                applyRecipe(target, source, &direction, &D_00218D58[0xF5]);
            } else if (mode == 1) {
                applyRecipe(target, source, &direction, &D_00218D58[0xFE]);
            }
        }
    }
}
