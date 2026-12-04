/* Rykan V, pinned: 912/976 bytes, first difference +0x0.
 * Recover the transform and effect-update lifetime across both joints and verify the mixed particle-dispatch ABI on all placements.
 */

typedef struct {
    float value[16];
} Transform;

typedef struct {
    char pad00[0x2C];
    unsigned int count;
} EffectConfig;

typedef struct Effect Effect;
struct Effect {
    char pad00[0x40];
    Transform *transform;
};

typedef struct {
    char pad00[0x6C];
    Effect *effects[16];
    unsigned char padac;
    unsigned char spawned;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

extern EffectConfig D_00222A50;
extern int D_00222A30[2];
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern float func_083888(int object, int transform, int joint);
extern int func_0EF808(Effect **out, EffectConfig *config, Transform *source, int a, int b, int c);
extern void func_0EF948(Effect *effect);
extern void func_12C0A0(float *out, Transform *transform, float *local);
extern void func_0EB5D8(float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7,
                        int mode, void *transform, float *velocity, unsigned int color,
                        int a, int b, int c, int d, int e, int f);

void func_035C68(Object *object)
{
    State *state = object->state;
    unsigned int count = D_00222A50.count;
    unsigned int joint;
    Transform transform;
    float direction[4];
    float velocity[4];

    for (joint = 0; joint < 2; ++joint) {
        Effect **slot = &state->effects[joint * count];
        unsigned int updateCount;
        unsigned int i;
        float randomValue;
        float scale;
        float lifetime;
        float roll;
        float elevation;
        float speed;
        float azimuth;
        float spread;

        func_083888((int)object, (int)&transform, D_00222A30[joint]);
        for (i = 0; i < 3; ++i) {
            float up = transform.value[4 + i];
            transform.value[4 + i] = -transform.value[8 + i];
            transform.value[8 + i] = up;
        }
        if (!state->spawned)
            func_0EF808(slot, &D_00222A50, &transform, 1, 1, 1);
        updateCount = D_00222A50.count;
        if (count != 0) {
            i = 0;
            do {
                Effect *effect = *slot;
                if (effect != 0) {
                    effect->transform = &transform;
                    func_0EF948(effect);
                }
                ++slot;
                ++i;
            } while (i < updateCount);
        }

        scale = (float)rand() * 4.656612873077393e-10f * 0.050000004f + 0.1f;
        randomValue = (float)rand() * 4.656612873077393e-10f;
        lifetime = randomValue + randomValue + 5.0f;
        roll = (float)rand() * 4.656612873077393e-10f * 0.8377581f - 0.41887906f;
        elevation = (float)rand() * 4.656612873077393e-10f * 1.5707964f - 0.7853982f;
        speed = (float)rand() * 4.656612873077393e-10f * 0.058333334f + 0.025000002f;
        randomValue = (float)rand() * 4.656612873077393e-10f;
        azimuth = (randomValue + randomValue) * 3.1415927f;
        velocity[3] = 1.0f;
        direction[0] = cosf(azimuth);
        direction[2] = sinf(azimuth);
        spread = sinf(elevation) * speed;
        direction[0] *= spread;
        direction[2] *= spread;
        direction[1] = cosf(elevation) * speed;
        func_12C0A0(velocity, &transform, direction);
        func_0EB5D8(scale, 0.0f, lifetime, lifetime, roll, 0.0f, 1.0f, 0.0f,
                     0, &transform.value[12], velocity, 0xFF204080U, 1, 5, 1, 0, 0, -1);
    }
    state->spawned = 1;
}
