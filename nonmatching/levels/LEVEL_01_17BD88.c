/* USA LEVEL_01.REL:0x17BD88, retained C attempt.
 * Relocates the HutDoor links, transforms the slot direction and registers the bounds.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 640 of 664 bytes, 161 differing words, first at +0xC.
 * Reopen with controls for the two pointer walkers and placement-specific table references.
 */
typedef struct Door Door;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    unsigned int options[3];
    char pad_18[0x1C];
} ModelPart;

typedef struct {
    char pad_00[4];
    ModelPart *parts;
    char pad_08[0x37];
    unsigned char variation;
} Model;

typedef struct {
    unsigned int links[10];
    unsigned int required, optional, anchor;
    float extent;
} DoorConfig;

typedef struct {
    unsigned short handle;
    unsigned char mode, wide;
    Door *owner;
    Vec3 direction;
    unsigned int words_14[3];
    unsigned char link_count, slot;
} DoorState;

struct Door {
    Vec4 basis[4];
    Model *model;
    unsigned char part;
    char pad_45[0xF];
    DoorConfig *config;
    DoorState *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char update_range;
};

typedef struct {
    char pad_00[4];
    Vec3 direction;
    char pad_10[0x10];
} Slot;

typedef struct {
    char data[0x68];
} RegionPool;

extern unsigned int D_00206D94;
extern Slot D_00207A58[11];
extern RegionPool D_0022F6F8[];
extern float fabsf(float);
extern void func_125D40(Vec3 *, Vec4 *, Vec3 *);
extern int func_081D90(void *, void *, void *);
extern void func_095270(RegionPool *, DoorState *, Vec4 *, Vec4 *, unsigned int);

static inline int resolve_door(unsigned int *word)
{
    unsigned int offset = *word;
    Door *target;

    if (offset == 0)
        return 0;
    target = (Door *)(D_00206D94 + offset);
    if (target->model == 0) {
        *word = 0;
        return 0;
    }
    *word = (unsigned int)target;
    return 1;
}

int func_17BD88(Door *door)
{
    DoorState *state = door->state;
    DoorConfig *config = door->config;
    ModelPart *part;
    Vec4 lo, hi;
    unsigned int flags;
    int wide;

    state->words_14[0] = 0;
    state->words_14[1] = 0;
    state->words_14[2] = 0;
    state->link_count = 0;
    while (state->link_count < 10 && resolve_door(&config->links[state->link_count]))
        ++state->link_count;

    resolve_door(&config->anchor);
    if (config->optional != 0)
        config->optional += D_00206D94;
    if (state->link_count == 0 && config->anchor == 0 && fabsf(config->extent) <= 1e-5f)
        return 0;
    if (config->required == 0)
        return 0;
    config->required += D_00206D94;

    if (state->slot == 11)
        state->slot = 0;
    door->update_range = 0x40;
    func_125D40(&state->direction, door->basis, &D_00207A58[state->slot].direction);
    state->mode = 2;
    state->handle = 0xFFFF;
    state->owner = door;

    part = &door->model->parts[door->part];
    flags = (door->flags & 0x1420) | 1;
    if (part->options[0] != 0)
        flags |= 0x80;
    if (part->options[1] != 0)
        flags |= 0x100;
    if (part->options[2] != 0)
        flags |= 0x200;
    if (door->model->variation == 1)
        flags |= 0x800;
    if ((door->flags & 8) != 0)
        flags |= 0x400;

    if (func_081D90(&lo, &hi, door) != 0) {
        wide = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->wide = wide;
        func_095270(&D_0022F6F8[wide], state, &lo, &hi, flags | 0x2000);
    }
    return 1;
}
