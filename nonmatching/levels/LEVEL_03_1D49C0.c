/* USA LEVEL_03.REL at 0x1D49C0. 388 of 412 bytes linked. The first differing
 * word is +0x18 at both reviewed placements. Recover the separate vector
 * live ranges and effect-table base setup before the helper calls.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct EffectRecord {
    unsigned int fields[0x68 / sizeof(unsigned int)];
} EffectRecord;

typedef struct Variant {
    char reserved_00[0xC];
    void *option_80;
    void *option_100;
    void *option_200;
    char reserved_18[0x1C];
} Variant;

typedef struct ActorClass {
    char reserved_00[4];
    Variant *variants;
    char reserved_08[0x37];
    unsigned char kind;
} ActorClass;

typedef struct Actor Actor;

typedef struct CallbackState {
    char reserved_00[3];
    unsigned char effect_applied;
    Actor *reference;
    Vec3 first_offset;
    Vec3 second_offset;
    unsigned char effect_index;
    char reserved_21;
    unsigned short flags;
} CallbackState;

typedef struct MotionState {
    float x;
    float z;
    char reserved_08[0x44];
    float scale;
} MotionState;

struct Actor {
    char reserved_00[0x20];
    Vec3 axis;
    char reserved_2c[4];
    Vec3 position;
    char reserved_3c[4];
    ActorClass *class_info;
    unsigned char variant;
    unsigned char state;
    char reserved_46[0xE];
    MotionState *motion;
    CallbackState *callback;
    char reserved_5c[8];
    int flags;
};

extern EffectRecord D_0024A578[];
extern void func_094EA0(EffectRecord *record, CallbackState *state,
                        const Vec3 *first, const Vec3 *second, int flags);

void func_1D49C0(Actor *actor)
{
    CallbackState *state = actor->callback;

    if (actor->state == 8) {
        Actor *reference = state->reference;
        Vec3 first, second;
        ActorClass *class_info;
        Variant *variant;
        int flags, reference_flags;
        unsigned int index;
        MotionState *motion;

        first.x = state->first_offset.x + reference->position.x;
        first.y = state->first_offset.y + reference->position.y;
        first.z = state->first_offset.z + reference->position.z;
        second.x = state->second_offset.x + reference->position.x;
        second.y = state->second_offset.y + reference->position.y;
        second.z = state->second_offset.z + reference->position.z;

        class_info = reference->class_info;
        variant = &class_info->variants[reference->variant];
        reference_flags = reference->flags;
        flags = (reference_flags & 0x1420) | 1;
        if (variant->option_80)
            flags |= 0x80;
        if (variant->option_100)
            flags |= 0x100;
        if (variant->option_200)
            flags |= 0x200;
        index = state->effect_index;
        state->effect_applied = index;
        if (class_info->kind == 1)
            flags |= 0x800;
        if (reference_flags & 8)
            flags |= 0x400;
        func_094EA0(&D_0024A578[index], state, &first, &second, flags | state->flags);

        motion = actor->motion;
        motion->x = actor->position.x + (actor->axis.x + actor->axis.x);
        motion->scale *= 1.5f;
        motion->z = actor->position.z + (actor->axis.z + actor->axis.z);
        actor->state = 9;
        actor->flags &= ~0xC00;
    }
}
