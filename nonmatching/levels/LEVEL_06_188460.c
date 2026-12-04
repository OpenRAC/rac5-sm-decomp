/* USA LEVEL_06.REL [0x188460, 0x18850C), registered effect render callback.
 * The pinned GNU EE route with -O2 -G0 links 172 bytes with 17 differing
 * words starting at +0x0C. The two aggregate copies have the expected size, but the
 * stack slots and scheduling differ. Reopen after recovering how the
 * by-value vector argument and its intermediate copy were constructed.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x8];
    float height;
    char pad_0C[4];
    float effect_parameters[10];
} EffectParent;

typedef struct EffectObject {
    char pad_00[0x58];
    EffectParent *parent;
} EffectObject;

typedef struct EffectPreset EffectPreset;
typedef struct RenderContext RenderContext;

extern void *memset(void *dst, int value, unsigned int size);
extern EffectPreset D_00383A28;
extern const float D_00206CF8[4];
extern void func_074A58(float *parameters, EffectPreset *preset, EffectObject *object,
                        const float *origin_offset, Vec3 scale, unsigned int alpha);

static __inline__ void PlayEffect(EffectParent *parent, EffectObject *object, Vec3 scale)
{
    func_074A58(parent->effect_parameters, &D_00383A28, object,
                D_00206CF8, scale, 0xFFFFFFFFU);
}

void func_188460(RenderContext *context, EffectObject *object)
{
    EffectParent *parent = object->parent;
    Vec3 copied_scale;
    Vec3 scale;

    memset(&scale, 0, sizeof(scale));
    scale.x = parent->height;
    scale.y = parent->height;
    scale.z = parent->height;
    copied_scale = scale;
    PlayEffect(parent, object, copied_scale);
}
