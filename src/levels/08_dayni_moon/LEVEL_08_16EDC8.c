/* RAC5 role
 * Symbol: func_16EDC8
 * Name: SetActiveWithAura
 * Kind: inferred
 * Subsystem: Level objects / Effects
 * Confidence: medium
 * Behavior: Switches an object on or off. Switching on installs two update
 *   handlers, sets the shared blend weight to 20 and creates an aura effect.
 *   Switching off removes the aura, frees a second effect and its positional
 *   sound when they exist, and releases a counted sound record.
 * Evidence: func_16ED30 and func_16ECE8 are stored in the graphics handler
 *   slots at 0xDC and 0xE0. func_035A78 creates the effect with a fixed key,
 *   func_0845F8 and func_084758 release it, and func_088AA8 stops a positional
 *   sound. The function is the first callback of a record built by the
 *   accepted initializer at LEVEL_08:0x16EEF0; which event calls it is assumed
 *   from its flag argument.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16EDC8; one complete USA placement
 */

/* LEVEL_08.REL:0x16EDC8 */
typedef struct Object Object;

typedef struct {
    char pad_00[0xDC];
    void (*after_update)(Object *object);
    void (*update)(Object *object);
} Handlers;

typedef struct {
    char pad_00[0x64];
    unsigned int flags;
} Effect;

typedef struct {
    int unknown_00;
    Effect *effect;
    char *sound;
} EffectSlot;

struct S1E7138;

typedef struct {
    char pad_00[0x2C];
    Effect *aura;
    char pad_30[0xC];
    EffectSlot slot;
    char counted_sound[0x2A];
} State;

struct Object {
    char pad_00[0x48];
    Handlers *handlers;
    char pad_4C[0xC];
    State *state;
};

extern void func_16ED30(Object *object);
extern void func_16ECE8(Object *object);
extern void func_035A30(Object *object, float weight);
extern Effect *func_035A78(Object *object);
extern void func_0845F8(Effect *effect, int notify);
extern void func_084758(Effect *effect);
extern void func_08FE38(unsigned int value);
extern void func_088AA8(char *sound);
extern void func_20ED08(struct S1E7138 *sound);

void func_16EDC8(Object *object, int active)
{
    State *state = object->state;
    EffectSlot *slot;
    Effect *aura;

    if (active) {
        object->handlers->after_update = func_16ED30;
        object->handlers->update = func_16ECE8;
        func_035A30(object, 20.0f);
        state->aura = func_035A78(object);
    } else {
        aura = state->aura;
        func_0845F8(aura, 1);
        if (aura->flags & 6)
            func_084758(aura);
        func_08FE38(2);

        slot = &state->slot;
        if (slot->effect != 0) {
            func_0845F8(slot->effect, 1);
            slot->effect = 0;
        }
        if (slot->sound != 0) {
            func_088AA8(slot->sound);
            slot->sound = 0;
        }
        func_20ED08((struct S1E7138 *)state->counted_sound);
    }
}
