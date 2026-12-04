typedef struct Actor Actor;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad_00[0x18];
    unsigned char flags;
    unsigned char pad_19[3];
} Slot;

typedef struct {
    unsigned char pad_00[0xC];
    const float *speed;
} SpeedEntry;

typedef struct {
    unsigned char pad_00[4];
    const SpeedEntry *entries;
} SpeedTable;

typedef struct {
    Actor *owner;
    float reference_x, reference_z;
    unsigned char pad_0C[0x24];
    Actor *reference;
    unsigned char pad_34[8];
    const SpeedTable *speeds;
    unsigned char pad_40[8];
    float reaction_scale;
} Steering;

typedef struct {
    unsigned char pad_00[0x18];
    Vec3 saved_position;
    unsigned char pad_24[0x10];
    Actor *spawned;
    Vec3 velocity;
    unsigned char pad_44[0x18];
    unsigned char reaction_count, slot, speed_index;
    unsigned char pad_5F;
    unsigned char descriptor, previous_mode;
} Runtime;

struct Actor {
    unsigned char pad_00[0x20];
    Vec3 direction;
    unsigned char pad_2C[4];
    Vec3 position;
    unsigned char pad_3C[9];
    unsigned char mode, submode;
    unsigned char pad_47[0xD];
    Steering *steering;
    union {
        Runtime *runtime;
        Slot *slots;
    } data;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned int tint;
    unsigned char pad_6C[4];
    float timer;
};

typedef struct {
    unsigned char pad_00[0xC];
    void (*reaction)(Actor *, Actor *);
    unsigned char pad_10[8];
    unsigned int animation;
} ActionDescriptor;

typedef struct {
    unsigned char pad_00[0x24];
    unsigned int key;
    unsigned char pad_28[0x1C];
} Template;

typedef struct {
    unsigned char pad_00[0x34];
    Template *entries;
    unsigned int count;
} TemplateDirectory;

extern TemplateDirectory *D_001F5990;
extern const ActionDescriptor D_00216498[];

extern Actor *func_076150(Template *entry, unsigned int key, Actor *owner, int flags);
extern void func_076268(Actor *actor, int notify);
extern void func_076738(Actor *actor, float blend, unsigned int animation);
extern void func_076908(Actor *actor, unsigned int animation, float blend,
                        int offset, int active, float time);
extern float func_025378(void);
extern void func_15BA68(Actor *owner, int slot);
extern void func_15BBE0(Actor *owner);

void func_1AF0A8(Actor *actor, unsigned int mode)
{
    Steering *steering = actor->steering;
    Runtime *state = actor->data.runtime;
    unsigned int animation;

    if (actor->mode == mode)
        return;
    if (actor->mode == 0x1D) {
        if (state->spawned != 0) {
            func_076268(state->spawned, 1);
            state->spawned = 0;
        }
        actor->flags &= ~0x800u;
    }
    switch (mode) {
    case 7:
        func_076738(actor, 0.0f, 7);
        if (steering->owner != 0)
            steering->owner->data.slots[state->slot].flags |= 4;
        break;
    case 8:
        animation = 8;
        goto play_animation;
    case 9:
        animation = 9;
        goto play_animation;
    case 0xA:
        func_076738(actor, 0.0f, 0);
        actor->flags |= 0x800;
        break;
    case 0xB:
        func_076738(actor, 0.0f, 0);
        break;
    case 0xC:
        animation = 1;
        goto play_animation;
    case 0xD:
        animation = 0;
        goto play_animation;
    case 0xE:
        steering->reaction_scale *= 1.5f;
        func_076908(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 0xF:
        func_076908(actor, 2, 0.125f, 0, 1, 0.0f);
        func_15BA68(steering->owner, state->slot);
        break;
    case 0x11:
        actor->submode = 0;
        animation = 3;
        goto play_animation;
    case 0x12:
        func_076908(actor, 0, 0.125f, 0, 1, 0.0f);
        actor->timer = func_025378();
        break;
    case 0x13:
        D_00216498[state->descriptor].reaction(steering->reference, actor);
        if (steering->owner != 0)
            steering->owner->data.slots[state->slot].flags |= 4;
        steering->reference_x = steering->reference->position.x;
        steering->reference_z = steering->reference->position.z;
        func_076908(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 0x14:
        actor->flags |= 8;
        if (state->slot != 0xFF &&
            (steering->owner->data.slots[state->slot].flags & 1) != 0)
            func_15BBE0(steering->owner);
        animation = 4;
        goto play_animation;
    case 0x15:
        actor->flags |= 0x40000;
        animation = 6;
        goto play_animation;
    case 0x16:
        actor->timer = 3.0f;
        animation = 0;
        goto play_animation;
    case 0x17:
        animation = 2;
    play_animation:
        func_076908(actor, animation, 0.125f, 0, 1, 0.0f);
        break;
    case 0x18:
        func_076908(actor, 16, 0.125f, 0, 1, 0.0f);
        break;
    case 0x19:
        state->saved_position = actor->position;
        state->velocity = actor->direction;
        func_076908(actor, D_00216498[state->descriptor].animation,
                    0.125f, 0, 1, 0.0f);
        steering->owner->data.slots[state->slot].flags |= 4;
        break;
    case 0x1C:
        func_076908(actor, 8, 1.0f, 0, 0, 0.0f);
        actor->timer = 0.0f;
        actor->flags |= 0x400;
        state->velocity.x = 0.0f;
        state->velocity.z = 0.0f;
        state->velocity.y = -0.016666668f;
        break;
    case 0x1D: {
        TemplateDirectory *directory;
        Template *entry = 0;
        unsigned int i;

        actor->flags |= 0x400;
        if (++state->reaction_count > 3) {
            actor->mode = 0x20;
            return;
        }
        actor->tint = 0xFFFF0000;
        actor->flags |= 0x840;
        actor->timer = 0.0f;
        state->previous_mode = actor->mode;
        state->saved_position = actor->position;
        directory = D_001F5990;
        for (i = 0; i < directory->count; ++i) {
            if (directory->entries[i].key == 0x69657FF4) {
                entry = &directory->entries[i];
                break;
            }
        }
        state->spawned = entry != 0 ? func_076150(entry, 0x720FC33F, actor, 0xFF) : 0;
        state->spawned->flags |= 0x40;
        state->spawned->tint = 0x33FFFFFF;
        break;
    }
    case 0x1E: {
        float speed;

        func_076908(actor, 13, 0.125f, 0, 1, 0.0f);
        actor->submode = 0;
        state->velocity.y = 0.15f;
        speed = *steering->speeds->entries[state->speed_index].speed * 0.033333335f;
        state->velocity.x = speed * actor->direction.x;
        state->velocity.z = speed * actor->direction.z;
        actor->timer = 0.0f;
        break;
    }
    case 0x1F:
        actor->submode = 0;
        break;
    }
    actor->mode = mode;
}

/*
 * USA LEVEL_06.REL 0x1AF0A8 to 0x1AF708 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1460 of 1632 code bytes, 392 differing words, first at +0x10.
 * Packed switch table has 26 differing words, first at +0x0.
 * Compare the shared animation call block and callback case layout after checking the source-level ownership of the descriptor table.
 */
