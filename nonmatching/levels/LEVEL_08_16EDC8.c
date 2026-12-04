/* USA LEVEL_08.REL [0x16EDC8, 0x16EEA4). */
typedef struct Actor Actor;
typedef struct Effect Effect;
typedef struct Sound Sound;
typedef struct SoundOwner SoundOwner;

typedef struct {
    char pad_00[0xDC];
    void (*after_update)(Actor *);
    void (*update)(Actor *);
} ActorHooks;

typedef struct {
    int word_00;
    Effect *effect;
    Sound *sound;
} EffectSlot;

typedef struct {
    char pad_00[0x2C];
    Effect *active;
    char pad_30[0xC];
    EffectSlot effects;
    char sound_owner[0x2A];
} ActorState;

struct Actor {
    char pad_00[0x48];
    ActorHooks *hooks;
    char pad_4C[0xC];
    ActorState *state;
};

struct Effect {
    char pad_00[0x64];
    unsigned int flags;
};

extern void func_16ED30(Actor *actor);
extern void func_16ECE8(Actor *actor);
extern void func_035A30(Actor *actor, float weight);
extern Effect *func_035A78(Actor *actor);
extern void func_0845F8(Effect *effect, int notify);
extern void func_084758(Effect *effect);
extern void func_08FE38(unsigned int mask);
extern void func_088AA8(Sound *sound);
extern void func_20ED08(SoundOwner *owner);

void func_16EDC8(Actor *actor, int active)
{
    ActorState *state = actor->state;
    EffectSlot *slot;
    Effect *effect;

    if (active) {
        actor->hooks->after_update = func_16ED30;
        actor->hooks->update = func_16ECE8;
        func_035A30(actor, 20.0f);
        state->active = func_035A78(actor);
    } else {
        effect = state->active;
        func_0845F8(effect, 1);
        if (effect->flags & 6)
            func_084758(effect);
        func_08FE38(2);

        slot = &state->effects;
        if (slot->effect != 0) {
            func_0845F8(slot->effect, 1);
            slot->effect = 0;
        }
        if (slot->sound != 0) {
            func_088AA8(slot->sound);
            slot->sound = 0;
        }
        func_20ED08((SoundOwner *)state->sound_owner);
    }
}
