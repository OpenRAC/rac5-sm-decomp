/* USA REL, pinned compiler and linker.
 * 1004/1032 text bytes, first difference 0x8.
 * Packed table first difference 0x8.
 * Revisit the original float temporaries across the chain placement and trigonometry calls.
 */
/* Multiplayer actor state transition. The third argument is supplied by
 * the callers and this body does not use it.
 */
typedef struct { float x, y; } Vec2;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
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

typedef struct ChainLink ChainLink;
struct ChainLink {
    ChainLink *next;
    unsigned char pad04[0x0b], kind;
    void *geometry;
    ChainLink *previous;
};
typedef struct {
    unsigned char pad00[0x2c];
    ChainLink link;
    unsigned char pad44[0x80];
    Vec4 destination;
    Vec3 origin;
    unsigned char padE0[8];
    int slot;
    unsigned char linked, active;
} ActorState;
typedef struct {
    unsigned char pad00[0x40];
    Model *model;
    unsigned char model_index, state, pad46[0x0e];
    Vec2 *position;
    ActorState *transition;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
} Actor;
typedef struct { unsigned char bytes[0x68]; } EntrySet;

extern int D_002E57A8[];
extern EntrySet D_001DE578[];
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern void func_15A980(Actor *, int, float);
extern int func_02E600(Vec2 *, float *, int);
extern int func_0749E8(void *, void *, void *);
extern void func_086608(EntrySet *, ChainLink *, Vec4 *, Vec4 *, unsigned int);
extern void func_118E70(char *, int, unsigned int, int, int);
extern void func_118F28(Actor *);

void func_15A578(Actor *actor, int requested_state, int flags_from_caller)
{
    unsigned char state = requested_state;
    unsigned char linked = 0;
    unsigned char active = 0;
    Vec2 *position = actor->position;
    ActorState *transition = actor->transition;

    if (actor->state == 4)
        D_002E57A8[transition->slot] = 0;

    switch (state) {
    case 1:
    case 2:
    case 5:
        actor->flags |= 0x420;
        break;
    case 3:
        actor->flags &= ~0x20u;
        actor->flags &= ~0x400u;
        linked = 1;
        active = 1;
        actor->timer = (float)rand() * (1.0f / 2147483648.0f) * 5.0f + 5.0f;
        func_15A980(actor, 0, 0.15f);
        break;
    case 4: {
        float angle, distance;

        actor->timer = 3.0f;
        actor->flags &= ~0x20u;
        actor->flags &= ~0x400u;
        angle = (float)rand() * (1.0f / 2147483648.0f);
        angle = (angle + angle) * 3.14159274f;
        linked = 1;
        active = 1;
        transition->destination.x = cosf(angle);
        transition->destination.z = sinf(angle);
        transition->destination.y = 0.0f;
        transition->destination.w = 1.0f;
        distance = (float)rand() * (1.0f / 2147483648.0f) * 10.0f;
        transition->destination.x *= distance;
        transition->destination.y *= distance;
        transition->destination.z *= distance;
        transition->destination.x += transition->origin.x;
        transition->destination.y += transition->origin.y;
        transition->destination.z += transition->origin.z;
        func_02E600(position, &transition->destination.x, 0);
        position->y = transition->destination.z;
        position->x = transition->destination.x;
        func_15A980(actor, 2, 0.15f);
        break;
    }
    }

    if (linked != transition->linked) {
        ChainLink *link = &transition->link;
        if (linked) {
            Vec4 first, second;
            ModelEntry *entry = &actor->model->entries[actor->model_index];
            unsigned int flags = (actor->flags & 0x1420) | 1;
            int kind;

            if (entry->f0c)
                flags |= 0x80;
            if (entry->f10)
                flags |= 0x100;
            if (entry->f14)
                flags |= 0x200;
            if (actor->model->mode == 1)
                flags |= 0x800;
            if (actor->flags & 8)
                flags |= 0x400;
            if (func_0749E8(&first, &second, link->geometry)) {
                kind = second.x - first.x > 8.0f || second.z - first.z > 8.0f;
                link->kind = kind;
                func_086608(&D_001DE578[kind], link, &first, &second, flags | 0x10);
            }
        } else if (link->previous) {
            link->previous->next = link->next;
            if (link->next)
                link->next->previous = link->previous;
            link->previous = 0;
        }
        transition->linked = linked;
    }

    if (active != transition->active) {
        if (active)
            func_118E70((char *)actor, 0x49, ~0u, 6, 6);
        else
            func_118F28(actor);
        transition->active = active;
    }
    actor->state = state;
}
