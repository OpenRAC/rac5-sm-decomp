/* RAC5 role
 * Symbol: func_166DC0
 * Name: StartStopObjectUpdate
 * Kind: descriptive
 * Subsystem: Level 04 / Object callbacks
 * Confidence: medium
 * Behavior: With a nonzero second argument it installs two callbacks on the
 *   object, sets the shared value to 20 and stores the record found for the
 *   object. With zero it releases that record, clears its flag bits when they
 *   are set, clears the slots of the object, stops both attached sounds and
 *   releases the effect.
 * Evidence: An accepted setup function stores this address as the first
 *   callback of a table. func_0327B8 writes one value and its maximum,
 *   func_07FAE8 releases an object, func_083F98 stops a sound and func_1E7138
 *   releases an effect. What the object is in the level is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x166DC0; one complete USA placement
 */

/* LEVEL_04.REL:0x166DC0 */
typedef struct Object Object;

typedef struct {
    char pad00[4];
    char *sound;
    char *record;
} Voices;

typedef struct {
    char pad00[0x90];
    char *part;
    char pad94[0xA0 - 0x94];
    Voices voices;
    char effect[0x80];
} State;

typedef struct {
    char pad00[0xDC];
    void (*update)(Object *object);
    void (*draw)(Object *object);
} Callbacks;

struct Object {
    char pad00[0x48];
    Callbacks *callbacks;
    char pad4C[0x58 - 0x4C];
    State *state;
};

extern void func_166C70(Object *object);
extern void func_166C28(Object *object);
extern void func_0327B8(void *object, float value);
extern int func_032800(int object);
extern void func_07FAE8(char *part, int notify);
extern void func_07FC48(char *part);
extern void func_08B080(unsigned int value);
extern void func_1E50F0(Object *object);
extern void func_083F98(char *record);
extern void func_1E7138(void *effect);

void func_166DC0(Object *object, int start)
{
    State *state = object->state;

    if (start) {
        object->callbacks->update = func_166C70;
        object->callbacks->draw = func_166C28;
        func_0327B8(object, 20.0f);
        state->part = (char *)func_032800((int)object);
    } else {
        char *part = state->part;
        Voices *voices;

        func_07FAE8(part, 1);
        if (*(int *)(part + 0x64) & 6)
            func_07FC48(part);
        func_08B080(2);
        voices = &state->voices;
        func_1E50F0(object);
        if (voices->sound) {
            func_07FAE8(voices->sound, 1);
            voices->sound = 0;
        }
        if (voices->record) {
            func_083F98(voices->record);
            voices->record = 0;
        }
        func_1E7138(state->effect);
    }
}
