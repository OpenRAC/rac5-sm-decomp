/* RAC5 role
 * Symbol: func_17B8C0
 * Name: HandleHit
 * Kind: descriptive
 * Subsystem: Enemies / Damage
 * Confidence: high
 * Behavior: Handles a hit on the object. Message 4 tries to freeze it. Any
 *   other message first ends a freeze, then does nothing when the shield
 *   absorbs the hit. A positive amount is taken from the health, scaled when
 *   the source is of kind 1, and at zero health the attached weapon is
 *   removed, the death effect is spawned and 3 is returned; a negative amount
 *   heals up to 20. Otherwise the two hit effects start and 2 is returned.
 * Evidence: func_1A44F0 and func_1A4428 start and end the frozen shell of
 *   the object, func_1E7080 tests the shield record, func_1D7A28 spawns the
 *   death object and func_07FAE8 removes the object. The function is only
 *   reached through a pointer; the three passed values are not interpreted
 *   here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17B8C0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17B8C0 */
typedef struct Object Object;

typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Class;

typedef struct {
    float time;
    Object *shell;
    void *voice;
} Freeze;

typedef struct {
    char pad_00[0x9C];
    Freeze freeze;
    unsigned char shield[0x30];
    float spark_D8;
    float hit_DC[10];
    Object *weapon;
    char pad_108[8];
    float health;
    char pad_114[6];
    unsigned char sprite;
} State;

typedef struct {
    int id;
} Info;

struct Object {
    char pad_00[0x40];
    Class *class_40;
    char pad_44;
    unsigned char state;
    char pad_46[0xE];
    Info *info;
    State *record;
};

extern float D_002273A8;
extern float D_00244820[];

extern int func_1A44F0(Object *object, Freeze *freeze, float *direction);
extern void func_1A4428(Object *object, Object *weapon, Freeze *freeze);
extern int func_1E7080(unsigned char *shield, Object *object, float damage, int message, int value1, int value2, int value3, Object *source);
extern void func_17B240(Object *weapon);
extern void func_1D7A28(Object *object, int id, float *vector, int variant);
extern void func_0B84A8(int sprite, float size);
extern void func_07FAE8(Object *object, int notify);
extern void func_1F4C80(float *flash, Object *object, Object *source, int unused);
extern void func_1F46A8(float *spark, Object *object, Object *source);

int func_17B8C0(Object *object, float damage, int message, int value1, int value2, int value3, Object *source)
{
    State *state = object->record;

    if (message == 4) {
        if (func_1A44F0(object, &state->freeze, D_00244820)) {
            object->state = 3;
            return 2;
        }
        return 0;
    }
    if (object->state == 3) {
        func_1A4428(object, state->weapon, &state->freeze);
        object->state = 0;
    }
    if (func_1E7080(state->shield, object, damage, message, value1, value2, value3, source))
        return 0;
    if (damage > 0.0f) {
        float health = state->health;
        float left;

        if (source->class_40->kind == 1)
            left = health - damage * D_002273A8;
        else
            left = health - damage;
        state->health = left;
        if (left <= 0.0f) {
            Info *info = object->info;

            func_17B240(state->weapon);
            state->weapon = 0;
            func_1D7A28(object, info->id, (float *)state, 0x34BED4A8);
            func_0B84A8(state->sprite, 0.0f);
            func_07FAE8(object, 1);
            return 3;
        }
    } else {
        state->health -= damage;
        if (state->health > 20.0f)
            state->health = 20.0f;
    }
    func_1F4C80(&state->spark_D8, object, source, 0);
    func_1F46A8(state->hit_DC, object, source);
    return 2;
}
