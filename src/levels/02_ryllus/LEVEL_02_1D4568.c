/* RAC5 role
 * Symbol: func_1D4568
 * Name: EnterTargetingState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Enters a state of a level object: timer, animation, sounds,
 *   launch vector and target claim.
 * Evidence: It calls func_031CC0 (PlaceFrameAtPathStart). Its case table has
 *   12 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D4568; one complete USA placement
 */

/* LEVEL_02.REL:0x1D4568 */
typedef struct Actor Actor;
typedef struct ClaimGroup ClaimGroup;
typedef struct Path Path;
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

typedef struct Link {
    struct Link *next;
    unsigned char pad04[0x10];
    struct Link **previous;
} Link;

typedef struct {
    Actor *actor;
    unsigned char pad04[8];
    unsigned char state;
} TargetSlot;

typedef struct {
    unsigned char pad00[0x54];
    TargetSlot *slots;
} TargetList;

typedef struct {
    unsigned char pad00[0x14];
    unsigned char flags;
    unsigned char pad15[3];
} Claim;

struct ClaimGroup {
    unsigned char pad00[0x54];
    Claim *claims;
};

typedef struct {
    unsigned char pad00[0x29];
    unsigned char action;
    unsigned char pad2A[6];
    TargetList *target_list;
    ClaimGroup *group;
    unsigned char pad38[4];
    Path *path;
    unsigned char pad40[8];
    unsigned char slot;
    unsigned char claim_index;
    unsigned char pad4A;
    unsigned char path_result;
} ActorState;

typedef struct {
    unsigned char pad00[0x14];
    float params[4];
} SoundSetup;

struct Actor {
    unsigned char pad00[0x20];
    float direction[4];
    float position[4];
    unsigned char pad40[5];
    unsigned char mode;
    unsigned char pad46[0xE];
    ActorState *state;
    Link *link;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
};

extern unsigned char D_003B04F8[];
extern SoundSetup *D_003B054C;
extern int rand(void);
extern float func_0834F8(Actor *actor, unsigned int index);
extern void func_0835F8(Actor *actor, unsigned int index, float x, int a, int b, float y);
extern void func_031CC0(ActorState *state, Actor *actor, Path *path, unsigned char *result);
extern void func_0E69C0(float *position, float *direction, void *setup, float *value);
extern void func_0872A0(Actor *actor, GDE_Sound *sound, Voice **handle, int loop,
                      int mode, int flag, unsigned char priority, int enabled,
                      float f0, float f1, float f2, float f3);
extern void func_167A78(ClaimGroup *group, unsigned char index);
extern void func_1679C8(ClaimGroup *group, unsigned char index, unsigned char slot);
extern int func_1D4B30(Actor *actor);
extern int func_1D5660(Actor *actor);

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

void func_1D4568(Actor *actor, unsigned char old_mode, unsigned char new_mode)
{
    ActorState *state;
    int needs_claim;
    int had_claim;

    if (old_mode == new_mode)
        return;
    state = actor->state;
    needs_claim = 0;

    switch (new_mode) {
    case 0:
        new_mode = 2;
        actor->timer = (float)RandomInt(60, 30);
        func_0834F8(actor, 2);
        break;
    case 1:
        state->action = 3;
        func_031CC0(state, actor, state->path, &state->path_result);
        func_0834F8(actor, 2);
        return;
    case 2:
        actor->timer = (float)RandomInt(60, 30);
        func_0835F8(actor, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 3:
        func_0835F8(actor, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        func_0835F8(actor, 6, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
        func_0835F8(actor, 4, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        needs_claim = 1;
        func_0835F8(actor, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        needs_claim = 1;
        func_0835F8(actor, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        needs_claim = 1;
        func_0835F8(actor, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 10:
        needs_claim = 1;
        func_0835F8(actor, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 11: {
        Link *link = actor->link;
        SoundSetup *sound;
        float strength;

        actor->flags |= 8;
        if (link->previous != 0) {
            *link->previous = link->next;
            if (link->next != 0)
                link->next->previous = link->previous;
            link->previous = 0;
        }
        strength = 20.0f;
        func_0E69C0(actor->position, actor->direction, D_003B04F8, &strength);
        sound = D_003B054C;
        if (sound != 0) {
            func_0872A0(actor, (GDE_Sound *)sound, 0, 0, 0, 0, 0, 1,
                        sound->params[0], sound->params[1], sound->params[2], sound->params[3]);
        }
        break;
    }
    default:
        break;
    }

    {
        unsigned int index = state->claim_index;
        Claim *claim = &state->group->claims[index];

        had_claim = (claim->flags >> 1) & 1;
    }
    if (had_claim) {
        if (needs_claim)
            goto check_existing_slot;
        func_167A78(state->group, state->claim_index);
        state->slot = 0xFF;
    } else if (needs_claim) {
        if (func_1D4B30(actor))
            func_1679C8(state->group, state->claim_index, state->slot);
        else
            func_1D4568(actor, actor->mode, 2);
    }

    if (had_claim) {
check_existing_slot:
        if (state->slot != 0 && state->target_list->slots[0].state < 2 &&
            func_1D5660(actor)) {
            func_167A78(state->group, state->claim_index);
            state->slot = 0;
            func_1679C8(state->group, state->claim_index, 0);
        }
    }

    actor->mode = new_mode;
}
