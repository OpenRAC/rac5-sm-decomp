/* Enter a Pokitaru actor state and update its linked entry and animation. */
/* USA REL, representative placement. 13 code words differ, first at +0x80. The table is exact.
   Revisit after the following evidence is available. Recover the original entry update and aliasing around case 6 before retrying. */
typedef struct Actor Actor;

typedef struct {
    unsigned char pad00[0x18];
    unsigned char flags;
    unsigned char pad19[3];
} LinkEntry;

typedef struct {
    unsigned char pad00[0x58];
    LinkEntry *entries;
} LinkOwner;

typedef struct {
    float target_x, target_z;
    unsigned char pad08[0x2C - 8];
    LinkOwner *owner;
    unsigned char pad30[0x10];
    float speed;
} Motion;

typedef struct {
    unsigned char pad00[0x30];
    float x;
    unsigned char pad34[4];
    float z;
} Target;

typedef struct {
    unsigned char pad00[0x40];
    Target *target;
    unsigned char pad44[0x60 - 0x44];
    unsigned char index;
} StateData;

struct Actor {
    unsigned char pad00[0x45];
    unsigned char state, state_flag;
    unsigned char pad47[0x54 - 0x47];
    Motion *motion;
    StateData *data;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
};

extern void func_07CB58(Actor *, float, unsigned int);
extern float func_07CC28(Actor *, unsigned int);
extern void func_07CD28(Actor *, unsigned int, float, int, int, float);
extern void func_16CA18(LinkOwner *, int);
extern void func_16CC50(LinkOwner *, int);
extern float func_026EC8(void);

void func_1BADE0(Actor *actor, int state)
{
    Motion *motion = actor->motion;
    StateData *data = actor->data;
    Target *target;

    if (actor->state == state) {
        return;
    }

    switch (state) {
    case 6:
        func_07CB58(actor, 0.0f, 7);
        if (motion->owner) {
            motion->owner->entries[data->index].flags |= 4;
        }
        break;
    case 7:
        func_07CD28(actor, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_07CD28(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
    case 11:
    case 13:
        actor->flags |= 0x20;
        func_07CC28(actor, 1);
        break;
    case 15:
        func_07CD28(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        motion->speed *= 1.5f;
        func_07CD28(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 17:
        func_07CD28(actor, 2, 0.125f, 0, 1, 0.0f);
        func_16CA18(motion->owner, data->index);
        break;
    case 19:
        actor->state_flag = 1;
        func_07CD28(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        func_07CD28(actor, 0, 0.125f, 0, 1, 0.0f);
        actor->timer = func_026EC8();
        break;
    case 21:
        if (motion->owner) {
            motion->owner->entries[data->index].flags |= 4;
        }
        target = data->target;
        motion->target_x = target->x;
        motion->target_z = target->z;
        func_07CD28(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 22:
        actor->flags |= 8;
        if (motion->owner->entries[data->index].flags & 1) {
            func_16CC50(motion->owner, data->index);
        }
        func_07CD28(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 23:
        func_07CD28(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 24:
        actor->timer = 3.0f;
        func_07CD28(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 25:
        func_07CD28(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 26:
        func_07CD28(actor, 16, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
