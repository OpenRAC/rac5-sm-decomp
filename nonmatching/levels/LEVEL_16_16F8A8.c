/* USA LEVEL_16:0x16F8A8. Class hit response.
 *
 * The trial profile emits 636 bytes. The first difference is at +0x1c in the
 * entry register moves and saves. Revisit the scalar callback argument
 * lifetimes and establish the provenance of the two element-indexed tables.
 * The trial link differs in 20 words at LEVEL_16.
 */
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

static __inline__ void ReleaseNode(State *state)
{
    Pool *pool = &D_001DE3F8[state->pool_index];

    if (state->node != 0xFFFF) {
        func_086440(pool, state->node);
        state->node = 0xFFFF;
    }
}

int func_16F8A8(Object *object, int event, int element, const float *point,
                const float *normal, Object *source, float damage)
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
        } else {
            Owner *owner = config->owner;

            if (owner)
                owner->slots[state->slot_index].flags &= ~4;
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
