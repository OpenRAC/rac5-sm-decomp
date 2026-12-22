/* RAC5 role
 * Symbol: func_154468
 * Name: ApplyDamageToObject
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a damage event for an object. It returns 1 when the
 *   object is disabled (flag 8 or mode 0x10) unless the event is 7, switches a
 *   linked effect on for event 6 and off for event 7, then subtracts the
 *   damage from the remaining health. It returns 2 while health is left; when
 *   health runs out, or for event 10, it releases the object's sweep record
 *   and linked slot or launches the object, credits the source and returns 3.
 * Evidence: The sweep record is freed through func_0868F0 with the table
 *   D_001DE578, func_145448 clears the linked slot, and func_113EB0 adds its
 *   second argument to a per-owner counter of the source. The names of events
 *   6, 7, 10 and 11 are still unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x154468; one complete USA placement
 */

/* LEVEL_19.REL:0x154468 */
typedef struct Object Object;
typedef struct LinkedObject LinkedObject;
typedef struct SweepTable SweepTable;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned short sweepIndex;
    unsigned char pad02, sweepTable;
    char pad04[0x20];
    Vec4 direction;
    char pad34[0x10];
    float health;
    char pad48[8];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x30];
    LinkedObject *linked;
} Settings;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

struct SweepTable {
    char data[0x68];
};

extern SweepTable D_001DE578[];
extern void func_0154A0(Object *, int, LinkedObject *, unsigned char);
extern void func_0868F0(SweepTable *, unsigned int);
extern void func_145448(LinkedObject *, unsigned char);
extern void func_183560(Vec4 *, Object *, const Vec3 *, const Vec4 *, Object *, float, float);
extern void func_154A90(Object *, int, int);
extern void func_113EB0(Object *, int);

static __inline__ void ReleaseSweep(SweepTable *table, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_0868F0(table, *index);
        *index = 0xFFFF;
    }
}

int func_154468(float damage, Object *object, int event, int unused,
                const Vec3 *point, const Vec4 *direction, Object *source)
{
    Settings *settings = object->settings;
    State *state = object->state;
    float health;

    if (event != 7 && ((object->flags & 8) || object->mode == 0x10))
        return 1;

    if (event == 6 && state->health > 0.0f) {
        func_0154A0(object, 1, settings->linked, state->slot);
    } else if (event == 7) {
        func_0154A0(object, 0, settings->linked, state->slot);
    } else if (event == 10) {
        ReleaseSweep(&D_001DE578[state->sweepTable], &state->sweepIndex);
        func_145448(settings->linked, state->slot);
        func_113EB0(source, 1);
        return 3;
    }

    health = state->health - damage;
    state->health = health;
    if (health <= 0.0f) {
        func_0154A0(object, 0, settings->linked, state->slot);
        if (event == 11) {
            ReleaseSweep(&D_001DE578[state->sweepTable], &state->sweepIndex);
            func_145448(settings->linked, state->slot);
        } else {
            func_183560(&state->direction, object, point, direction, source,
                        0.26666668f, 0.23333335f);
            func_154A90(object, object->mode, 0x14);
        }
        func_113EB0(source, 1);
        return 3;
    }
    return 2;
}
