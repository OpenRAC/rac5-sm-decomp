/* RAC5 role
 * Symbol: func_16F8A8
 * Name: HandleRobotHeadHit
 * Kind: descriptive
 * Subsystem: Objects / RobotHeadMP
 * Confidence: medium
 * Behavior: Handles a hit or status event for a robot head. In states 7 and
 *   8 every event except 7 is ignored and 1 is returned. Events 6 and 7 switch
 *   a slot effect on and off and the damage is taken from the active time.
 *   When that time runs out, events 10 and 11 release the pooled node and the
 *   slot at once, any other event starts state 7 with an impulse; the source
 *   is credited and 3 is returned. Otherwise a hit may start state 12 and 2 is
 *   returned.
 * Evidence: func_16FB28 changes the state byte, func_086440 frees a node of
 *   the table D_001DE3F8 and func_113708 adds a point to the source. The
 *   object is identified by its position between the RobotHeadMP callbacks.
 *   The event numbers and the two strengths read from D_001D7700 and
 *   D_001D7710 have no known names.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16F8A8; one complete USA placement
 */

/* LEVEL_16.REL:0x16F8A8 */
typedef struct Object Object;

typedef struct Slot {
    char pad0[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct Owner {
    char pad0[0x58];
    Slot *slots;
} Owner;

typedef struct Config {
    char pad0[0x30];
    Owner *owner;
} Config;

typedef struct State {
    unsigned short node;
    char pad2;
    unsigned char pool_index;
    char pad4[0x3C];
    float impulse[4];
    char pad50[0x10];
    float active_time;
    float recovery_time;
    unsigned char slot_index;
} State;

struct Object {
    char pad0[0x45];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
};

typedef struct Pool {
    char pad0[0x60];
    struct Entry *entries;
    struct Node *nodes;
} Pool;

extern Pool D_001DE3F8[];
extern float D_001D7700[];
extern float D_001D7710[];
extern void func_0155D8(Object *object, int enabled, Owner *owner, unsigned char slot);
extern void func_086440(Pool *pool, unsigned int index);
extern void func_14B0E0(Owner *owner, unsigned int slot);
extern void func_1868C8(float *impulse, Object *object, const float *point,
                        const float *normal, Object *source, float scale, float height);
extern void func_16FB28(Object *object, int mode);
extern void func_113708(Object *source, int mode);

static __inline__ void ReleaseHandle(Pool *pool, unsigned short *node)
{
    if (*node != 0xFFFF) {
        func_086440(pool, *node);
        *node = 0xFFFF;
    }
}

static __inline__ void ReleaseNode(State *state)
{
    ReleaseHandle(&D_001DE3F8[state->pool_index], &state->node);
}

int func_16F8A8(Object *object, int event, int element, float damage, const float *point,
                const float *normal, Object *source)
{
    Config *config = object->config;
    State *state = object->state;

    if ((unsigned int)(object->mode - 7) < 2 && event != 7)
        return 1;

    if (event == 10)
        goto remove;
    if (event == 6 && 0.0f < state->active_time) {
        func_0155D8(object, 1, config->owner, state->slot_index);
    } else if (event == 7) {
        func_0155D8(object, 0, config->owner, state->slot_index);
    }

    state->active_time -= damage;
    if (state->active_time <= 0.0f) {
        func_0155D8(object, 0, config->owner, state->slot_index);
        if (event == 11) {
remove:
            ReleaseNode(state);
            func_14B0E0(config->owner, state->slot_index);
            func_113708(source, 1);
            return 3;
        } else {
            Owner *owner = config->owner;

            if (owner) {
                Slot *slot = &owner->slots[state->slot_index];

                slot->flags &= ~4;
            }
            func_1868C8(state->impulse, object, point, normal, source,
                        D_001D7700[element], D_001D7710[element]);
            ReleaseNode(state);
            func_16FB28(object, 7);
        }
        func_113708(source, 1);
        return 3;
    }

    if (1.5f <= state->recovery_time && object->mode != 12 && element != 0) {
        func_16FB28(object, 12);
        state->recovery_time = 0.0f;
    }
    return 2;
}
