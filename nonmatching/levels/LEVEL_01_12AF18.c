/* USA LEVEL_01.REL at 0x12AF18. Retained C candidate.
 * Pinned link: 372 of 372 bytes, 71 differing words, first at +0x0.
 * Reopen when this check is possible. Reconcile the allocator debug arguments and establish the per-level bindings.
 */
typedef struct ModelParts ModelParts;
typedef struct AnimationSource AnimationSource;
typedef struct AnimationState AnimationState;

typedef struct {
    char pad_00[4];
    char *model;
    AnimationSource *source;
    char pad_0C[0x28];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x0C];
    void *asset;
    char pad_18[0x24];
    unsigned char have_variants;
    unsigned char extra_animation;
} Descriptor;

typedef struct {
    void *buffer;
    char pad_04[0x58];
    char state_a[0x28];
    char state_b[0x28];
    char state_c[0x3C];
} Runtime;

typedef struct {
    char pad_00[0x40];
    Descriptor *descriptor;
    unsigned char variant;
    char pad_45[3];
    Runtime *runtime;
} Instance;

extern char D_00218030[];
extern unsigned int func_10F6F0(unsigned int align,
        unsigned int size, int asset_type, char *file, unsigned int line);
extern int func_089B60(AnimationSource *source, unsigned int mask, int parts,
                       AnimationState *state);

void func_12AF18(Instance *instance)
{
    Descriptor *descriptor = instance->descriptor;
    Variant *variant;
    AnimationSource *source;
    Runtime *runtime;
    ModelParts **parts;

    if (!descriptor->asset) {
        instance->descriptor = 0;
        return;
    }
    if (!descriptor->have_variants)
        return;
    variant = &descriptor->variants[instance->variant];
    if (!variant->model) {
        instance->descriptor = 0;
        return;
    }
    source = variant->source;
    if (!source)
        return;

    runtime = (Runtime *)func_10F6F0(
        16, 0xE8, 0, D_00218030, 0x4A7);
    instance->runtime = runtime;
    if (!runtime) {
        instance->descriptor = 0;
        return;
    }

    parts = (ModelParts **)(variant->model + 0x20);
    func_089B60(source, ~0U, (int)parts, (AnimationState *)runtime->state_a);
    func_089B60(source, ~0U, (int)parts, (AnimationState *)runtime->state_b);
    if (instance->descriptor->extra_animation)
        func_089B60(source, ~0U, (int)parts, (AnimationState *)runtime->state_c);

    {
        unsigned int count = *((unsigned int *)*parts + 1);
        void *buffer = (void *)func_10F6F0(
            16, count * 0x30, 0, D_00218030, 0x4C2);
        instance->runtime->buffer = buffer;
    }
    instance->descriptor->variants[instance->variant].model = variant->model;
}
