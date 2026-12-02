/*
 * USA LEVEL_01.REL:0x1D1A50, pinned -O2 -G0.
 * 356/384 linked bytes, 94 differing words,
 * first difference at +0x0.
 * Reopen when evidence can confirm configuration field widths and the order
 * of stack stores for 1026E8.
 */

typedef struct { float x, y, z; } Vec3;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x1B4];
    Vec3 motion;
    char pad1C0[0xB0];
    float speed;
} EffectSource;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 backward;
    Vec3 position;
    float scale;
    float offset_x;
    float offset_z;
    const void *config;
    Vec3 velocity;
} Effect;

extern EffectSource D_00235140;
extern const char D_00398B58[];
extern unsigned int D_00209114;
extern float floorf(float value);
extern void func_1026E8(unsigned int flags, Effect *effect, int count,
                        float intensity, float time_scale);

void func_1D1A50(const Transform *transform, float elapsed)
{
    Effect effect;
    float speed = (D_00235140.speed * 30.0f) * 0.25f;
    float count;
    unsigned int flags;

    effect.position.x = transform->position.x;
    effect.scale = 0.9238795042037964f;
    effect.velocity.z = speed * D_00235140.motion.z;
    effect.velocity.x = speed * D_00235140.motion.x;
    effect.velocity.y = speed * D_00235140.motion.y;
    effect.right.x = transform->right.x;
    effect.right.y = transform->right.y;
    effect.right.z = transform->right.z;
    effect.up.x = transform->up.x;
    effect.up.y = transform->up.y;
    effect.up.z = transform->up.z;
    effect.backward.x = -transform->forward.x;
    effect.backward.y = -transform->forward.y;
    effect.backward.z = -transform->forward.z;
    effect.position.y = transform->position.y;
    effect.position.z = transform->position.z;
    effect.offset_x = 0.0f;
    effect.offset_z = 0.0f;
    flags = D_00209114;
    effect.config = D_00398B58;

    count = floorf(elapsed + 3.3333334922790527f);
    if (effect.offset_x < count) {
        float time_scale = 0.29999998211860657f;

        func_1026E8(flags, &effect, (int)count, (1.0f - elapsed) * time_scale, time_scale);
    }
}
