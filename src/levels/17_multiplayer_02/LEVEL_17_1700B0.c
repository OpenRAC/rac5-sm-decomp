/* RAC5 role
 * Symbol: func_1700B0
 * Name: UpdateMeleeStrike
 * Kind: descriptive
 * Subsystem: Actors / Attack
 * Confidence: medium
 * Behavior: While the time value of the object is between 0.5667 and 0.7,
 *   and the target has flag bit 0 set and passes the range and cone test, it
 *   calls the target's class callback once with a damage value taken from the
 *   table row for D_001C3920 - 16. When func_070188 reports the end of the
 *   motion it clears the once-only flag, asks func_16ECE0 for the next mode
 *   and hands it to func_16E838, replacing mode 14 by 15.
 * Evidence: func_013CE0 compares height difference, squared distance and
 *   facing cosine of the two objects, and the byte at state + 0x55 blocks a
 *   second strike. The meaning of modes 14 and 15 is still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1700B0; one complete USA placement
 */

/* LEVEL_17.REL:0x1700B0 */
typedef struct Object Object;
typedef struct Target Target;

typedef struct TargetClass {
    char pad_00[0x20];
    int (*strike_20)(Target *target, int event, int kind, void *position, void *direction, Object *source, float damage);
} TargetClass;

struct Target {
    char pad_00[0x40];
    TargetClass *class_40;
    char pad_44[0x64 - 0x44];
    unsigned int flags_64;
};

typedef struct State {
    char pad_00[0x50];
    Target *target_50;
    char pad_54[1];
    unsigned char struck_55;
} State;

struct Object {
    char pad_00[0x20];
    char direction_20[0x10];
    char position_30[0x15];
    unsigned char mode_45;
    char pad_46[0x58 - 0x46];
    State *state_58;
};

typedef struct AttackTuning {
    char pad_00[0x10];
    float damage_10;
    char pad_14[0x0C];
} AttackTuning;

extern int D_001C3920;
extern AttackTuning D_001C2150[];
extern float func_070160(Object *object);
extern int func_013CE0(Object *object, Target *target, float height, float distance_squared, float cosine);
extern int func_070188(Object *object, int flag);
extern int func_16ECE0(Object *object);
extern void func_16E838(Object *object, int from, int to);

void func_1700B0(Object *object)
{
    State *state = object->state_58;
    Target *target;
    const float end = 0.7f;
    float time = func_070160(object);
    int next;

    if (state->struck_55 == 0 && ((target = state->target_50)->flags_64 & 1) != 0 && 0.56666666f <= time && time < end
        && func_013CE0(object, target, 1.0f, 4.0f, end) != 0) {
        state->target_50->class_40->strike_20(state->target_50, 2, 1, object->position_30, object->direction_20, object,
                                              D_001C2150[D_001C3920 - 16].damage_10);
        state->struck_55 = 1;
    }
    if (func_070188(object, 0) != 0) {
        state->struck_55 = 0;
        next = func_16ECE0(object);
        if (next == 14)
            func_16E838(object, object->mode_45, 15);
        else
            func_16E838(object, object->mode_45, next & 0xFF);
    }
}
