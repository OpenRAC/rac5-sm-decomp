/* RAC5 role
 * Symbol: func_1CDCA0
 * Name: EnterObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Enters a state of a level object: updates its linked entry and
 *   starts the animation.
 * Evidence: Its case table has 21 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CDCA0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CDCA0 */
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

extern void func_07FFB8(Actor *, float, unsigned int);
extern float func_080088(Actor *, unsigned int);
extern void func_080188(Actor *, unsigned int, float, int, int, float);
extern void func_177958(LinkOwner *, int);
extern void func_177AD0(LinkOwner *, int);
extern float func_026B58(void);

static inline LinkEntry *GetEntry(LinkOwner *owner, int index)
{
    return &owner->entries[index];
}

static inline void SetUsed(LinkOwner *owner, int index)
{
    GetEntry(owner, index)->flags |= 4;
}

static inline int IsUsed(LinkOwner *owner, int index)
{
    return GetEntry(owner, index)->flags & 1;
}

void func_1CDCA0(Actor *actor, int state)
{
    Motion *motion = actor->motion;
    StateData *data = actor->data;
    Target *target;

    if (actor->state == state) {
        return;
    }

    switch (state) {
    case 6:
        func_07FFB8(actor, 0.0f, 7);
        if (motion->owner) {
            SetUsed(motion->owner, data->index);
        }
        break;
    case 7:
        func_080188(actor, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_080188(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
    case 11:
    case 13:
        actor->flags |= 0x20;
        func_080088(actor, 1);
        break;
    case 15:
        func_080188(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        motion->speed *= 1.5f;
        func_080188(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 17:
        func_080188(actor, 2, 0.125f, 0, 1, 0.0f);
        func_177958(motion->owner, data->index);
        break;
    case 19:
        actor->state_flag = 1;
        func_080188(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        func_080188(actor, 0, 0.125f, 0, 1, 0.0f);
        actor->timer = func_026B58();
        break;
    case 21:
        if (motion->owner) {
            SetUsed(motion->owner, data->index);
        }
        target = data->target;
        motion->target_x = target->x;
        motion->target_z = target->z;
        func_080188(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 22:
        actor->flags |= 8;
        if (IsUsed(motion->owner, data->index)) {
            func_177AD0(motion->owner, data->index);
        }
        func_080188(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 23:
        func_080188(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 24:
        actor->timer = 3.0f;
        func_080188(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 25:
        func_080188(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 26:
        func_080188(actor, 16, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
