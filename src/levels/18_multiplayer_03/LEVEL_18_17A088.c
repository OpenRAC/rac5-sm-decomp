/* USA LEVEL_18.REL, 0x17A088. ShockSoldierMP event callback.
 * The GNU EE trial route reproduces 872 bytes. The default profile
 * differs first at +0x04.
 * The registration descriptor supplies the live class event method.
 * Reopen with accepted caller contracts reconciled and the module linked.
 */

struct Actor;
struct ActorSlots;
struct ChainOwner;

typedef int (*EventHandler)(struct Actor *actor, int event, int variant,
                            const float *origin, const float *direction,
                            struct Actor *other, float step);

typedef struct ActorClass {
    char pad00[0x20];
    EventHandler handle_event;
    unsigned int tag;
} ActorClass;

typedef struct ActorConfig {
    char pad00[0x2C];
    struct ActorSlots *slots;
} ActorConfig;

typedef struct ImpactMotion {
    float direction[4];
    unsigned int field10;
    unsigned int field14;
    float reciprocalScale;
} ImpactMotion;

typedef struct {
    unsigned short chain_index;
    char pad02;
    unsigned char chain_group;
    char pad04[0x28];
    float timer;
    ImpactMotion impulse;
    char pad4C[0x0C];
    int handles[4];
    char pad68[0x30];
    float accumulated;
    char pad9C[0x10];
    unsigned char slot;
    char padAD[2];
    unsigned char hit_gate;
} SoldierState;

typedef struct Actor {
    char pad00[0x20];
    float direction[4];
    float pos[4];
    ActorClass *type;
    char pad44;
    unsigned char mode;
    char pad46[0xE];
    ActorConfig *config;
    void *state;
    char pad5C[8];
    int flags;
} Actor;

typedef struct {
    char pad00[0x59C];
    Actor *proxy;
    char pad5A0[0x3C0];
    unsigned long flags;
    char pad968[0x1C];
    Actor *saved_actor;
} Player;

struct ChainOwner {
    char pad00[0x68];
};

typedef struct {
    char pad00[0x10];
    float step;
    char pad14[0xC];
} ModeParams;

extern int D_001D1A20;
extern ModeParams D_001D0250[];
extern unsigned char D_001DFFB0[];
extern float D_001D8A68[], D_001D8A78[];
extern struct ChainOwner D_001DE778[];

extern void func_014DF0(Actor *actor, int enabled, struct ActorSlots *slots, unsigned char index);
extern void func_188C18(Actor *actor, int *handles);
extern void func_085D88(struct ChainOwner *owner, unsigned int index);
extern void func_149858(struct ActorSlots *slots, int index);
extern void func_1124C0(Actor *actor, int amount);
extern void func_186F00(ImpactMotion *impulse, Actor *actor, const float *origin,
                        const float *direction, Actor *other, float first, float second);
extern void func_17A3F0(Actor *actor, unsigned char mode);

static __inline__ void release_chain(SoldierState *state)
{
    struct ChainOwner *chain;
    int offset = state->chain_group * 0x68;
    offset += (int)D_001DE778;
    chain = (struct ChainOwner *)offset;

    if (state->chain_index != 0xFFFF) {
        func_085D88(chain, state->chain_index);
        state->chain_index = 0xFFFF;
    }
}

int func_17A088(Actor *actor, int event, int variant,
               const float *origin, const float *direction, Actor *other, float step)
{
    SoldierState *state = actor->state;
    ActorConfig *config = actor->config;

    if (other != 0 && other->type->tag == 0x9707D8E6u && state->hit_gate != 0) {
        Player *player = *(Player **)other->state;
        if ((player->flags & 0x80000000000UL) == 0) {
            Actor *saved = player->saved_actor;
            Actor *proxy = player->proxy;

            player->saved_actor = 0;
            if (proxy != 0) {
                proxy->type->handle_event(proxy, 12, 1, actor->pos, actor->direction,
                                          actor, D_001D0250[D_001D1A20 - 16].step);
            }
            player->saved_actor = saved;
        }
    }

    if (event == 6 && 0.0f < state->timer) {
        func_014DF0(actor, 1, config->slots, state->slot);
    } else if (event == 7) {
        func_014DF0(actor, 0, config->slots, state->slot);
    } else if (event == 10) {
        func_188C18(actor, state->handles);
        release_chain(state);
        func_149858(config->slots, state->slot);
        func_1124C0(other, 1);
        return 3;
    }

    if (actor->mode == 15)
        return 1;

    state->timer -= step;
    func_188C18(actor, state->handles);
    if (state->timer <= 0.0f) {
        func_014DF0(actor, 0, config->slots, state->slot);
        if (event == 11) {
            release_chain(state);
            func_149858(config->slots, state->slot);
        } else {
            func_186F00(&state->impulse, actor, origin, direction, other,
                        D_001D8A68[variant], D_001D8A78[variant]);
            actor->flags |= 8;
            func_17A3F0(actor, 15);
        }
        func_1124C0(other, 1);
        if (D_001D1A20 == 7 && (unsigned int)(D_001DFFB0[0xC] - 1) < 0x3F)
            ++D_001DFFB0[8];
        return 3;
    }

    if (variant != 0 && 3.0f <= state->accumulated) {
        func_17A3F0(actor, 14);
        state->accumulated = 0.0f;
    }
    return 2;
}
