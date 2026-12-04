/* USA REL, pinned compiler and linker.
 * 992/984 text bytes, first difference 0x28.
 * Packed table first difference 0x0.
 * Revisit the original position-vector layout and five-argument spawn call.
 */
/* Kalidon actor state transition and reinstatement of the linked entry. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    unsigned char pad00[0x18], flags, pad19[3];
} Entry;
typedef struct {
    unsigned char pad00[0x58];
    Entry *entries;
} Owner;
typedef struct {
    unsigned char pad00[0x0c];
    void *f0c, *f10, *f14;
    unsigned char pad18[0x1c];
} ModelEntry;
typedef struct {
    unsigned char pad00[4];
    ModelEntry *entries;
    unsigned char pad08[0x37], mode;
} Model;
typedef struct {
    unsigned char pad00[4];
    struct {
        unsigned char pad00[0x10];
        float x, y, z;
    } *target;
} PositionSource;
typedef struct {
    float x, z;
    unsigned char pad08[0x24];
    Owner *owner;
    unsigned char pad30[0x10];
    PositionSource *positions;
} ActorData;
typedef struct Actor Actor;
typedef struct {
    unsigned char pad00[3], active_index;
    Actor *linked;
    Vec3 first, second;
    unsigned char index, pad21;
    unsigned short entry_flags;
    unsigned char pad24[0x1c];
    int slot;
    unsigned char pad44[0x14];
    int started;
    unsigned char pad5c[0x0a], phase, phase_counter;
} ActorState;
struct Actor {
    unsigned char pad00[0x20];
    Vec4 side, position;
    Model *model;
    unsigned char model_index, state, timer_byte, pad47[0x0d];
    ActorData *data;
    ActorState *transition;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
};
typedef struct { unsigned char bytes[0x68]; } EntrySet;

extern EntrySet D_0024A578[];
extern void func_094EA0(EntrySet *, ActorState *, Vec4 *, Vec4 *, unsigned int);
extern void func_07CB08(Actor *, unsigned int, float, int, int, float);
extern void func_167F50(Owner *, int);
extern void func_1680C8(Owner *, int);

void func_162010(Actor *actor, int state)
{
    ActorData *data = actor->data;
    ActorState *transition = actor->transition;

    if (actor->state == state)
        return;
    if (actor->state == 17) {
        Actor *linked = transition->linked;
        Vec4 first, second;
        ModelEntry *model;
        unsigned int flags;
        unsigned int original_flags;
        unsigned int mode;
        unsigned char index;

        first.x = transition->first.x + linked->position.x;
        first.y = transition->first.y + linked->position.y;
        first.z = transition->first.z + linked->position.z;
        second.x = transition->second.x + linked->position.x;
        second.y = transition->second.y + linked->position.y;
        second.z = transition->second.z + linked->position.z;
        model = &linked->model->entries[linked->model_index];
        original_flags = linked->flags;
        mode = linked->model->mode;
        flags = (original_flags & 0x1420) | 1;
        if (model->f0c)
            flags |= 0x80;
        if (model->f10)
            flags |= 0x100;
        if (model->f14)
            flags |= 0x200;
        index = transition->index;
        transition->active_index = index;
        if (mode == 1)
            flags |= 0x800;
        if (original_flags & 8)
            flags |= 0x400;
        func_094EA0(&D_0024A578[index], transition, &first, &second,
                    flags | transition->entry_flags);
    }

    switch (state) {
    case 6:
        actor->flags |= 0x20;
        break;
    case 8:
        func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_07CB08(actor, 9, 0.125f, 0, 1, 0.0f);
        func_167F50(data->owner, transition->slot);
        break;
    case 11:
        actor->timer_byte = 0;
        if (!transition->phase) {
            transition->phase_counter = 0;
            transition->phase = 1;
        }
        func_07CB08(actor, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_07CB08(actor, 6, 0.125f, 0, 1, 0.0f);
        actor->timer = 1.5f;
        break;
    case 13:
        transition->started = 1;
        data->x = data->positions->target->x;
        data->z = data->positions->target->z;
        func_07CB08(actor, 11, 0.125f, 0, 1, 0.0f);
        break;
    case 14:
        actor->timer = 3.0f;
        func_07CB08(actor, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        func_07CB08(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        func_07CB08(actor, 0, 0.1f, 0, 1, 0.0f);
        break;
    case 19:
        actor->timer = 0.0f;
        actor->flags |= 8;
        if (data->owner->entries[transition->slot].flags & 1)
            func_1680C8(data->owner, transition->slot);
        func_07CB08(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        actor->timer = 0.0f;
        func_07CB08(actor, 5, 0.125f, 0, 1, actor->timer);
        break;
    case 18:
        data->x = actor->position.x + actor->side.x * 3.0f;
        data->z = actor->position.z + actor->side.z * 3.0f;
        func_07CB08(actor, 11, 0.125f, 0, 1, 0.0f);
        break;
    case 21:
        func_07CB08(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
