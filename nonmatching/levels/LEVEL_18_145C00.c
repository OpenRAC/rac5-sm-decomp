/*
 * Translates a pair of offsets from the target position before applying a profile and setting actor mode.
 *
 * The pinned route emits 368 of 372 bytes.
 * Linked comparisons differ by 55 words starting at +0x4.
 *
 * Recover the model-slot and profile stride live ranges and compare flag
 * scheduling with the original callback.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved00[0xc];
    unsigned int option0;
    unsigned int option1;
    unsigned int option2;
    unsigned char reserved18[0x1c];
} ModelSlot;

typedef struct {
    unsigned char reserved00[4];
    ModelSlot *slots;
    unsigned char reserved08[0x37];
    unsigned char use_class_option;
} ModelClass;

typedef struct {
    unsigned char reserved00[0x30];
    Vec3 position;
    unsigned char reserved3c[4];
    ModelClass *model;
    unsigned char model_slot;
    unsigned char mode;
    unsigned char reserved46[0x12];
    void *state;
    unsigned char reserved5c[8];
    unsigned int flags;
} Actor;

typedef struct {
    unsigned char reserved00[3];
    unsigned char active_profile;
    Actor *target;
    Vec3 start_offset;
    Vec3 end_offset;
    unsigned char profile;
    unsigned char reserved21;
    unsigned short flags;
    unsigned char reserved24[8];
    float parameter;
} State;

typedef struct {
    unsigned char bytes[0x68];
} Profile;

typedef struct {
    unsigned char reserved00[4];
    float parameter;
    unsigned char reserved08[0x18];
} ModeProfile;

extern const Profile D_001DE778[];
extern const ModeProfile D_001D0250[];
extern int D_001D1A20;

extern void func_0857A0(const Profile *profile, State *state,
                        const Vec3 *start, const Vec3 *end, unsigned int flags);
extern void func_144E60(Actor *actor, unsigned char mode);

static __inline__ void AddPosition(Vec3 *out, const Vec3 *offset, const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

void func_145C00(Actor *actor)
{
    State *state = actor->state;
    Actor *target = state->target;
    ModelClass *model;
    ModelSlot *slot;
    unsigned int flags;
    Vec3 start;
    Vec3 end;

    AddPosition(&start, &state->start_offset, &target->position);
    AddPosition(&end, &state->end_offset, &target->position);

    model = target->model;
    slot = &model->slots[target->model_slot];
    flags = (target->flags & 0x1420) | 1;
    if (slot->option0)
        flags |= 0x80;
    if (slot->option1)
        flags |= 0x100;
    if (slot->option2)
        flags |= 0x200;
    if (model->use_class_option == 1)
        flags |= 0x800;
    if (target->flags & 8)
        flags |= 0x400;

    state->active_profile = state->profile;
    func_0857A0(&D_001DE778[state->profile], state, &start, &end, flags | state->flags);
    state->parameter = D_001D0250[D_001D1A20 - 16].parameter;
    actor->mode = 0xff;
    func_144E60(actor, 4);
}
