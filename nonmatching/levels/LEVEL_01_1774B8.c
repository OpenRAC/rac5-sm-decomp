/* RAC5 role
 * Symbol: func_1774B8
 * Name: SpreadOrbitCars
 * Kind: descriptive
 * Subsystem: Flying cars / Orbit
 * Confidence: high
 * Behavior: Per-frame update of a flying car orbit. It counts the age of
 *   the object up by one. In state 1 it fills the whole orbit once with
 *   cars: it walks from angle 0 to the sweep and emits one car per step,
 *   where the step is either the spacing in frames times the angular speed
 *   or, when a car count is set, the sweep divided by that count. It stops
 *   early when no car can be emitted and then returns to state 0.
 * Evidence: The class table names this slot
 *   FlyingCarLightweightOrbit::update. func_1768B8 emits one element for
 *   the object at an angle and returns 0 when none is left. The sweep is
 *   written by the activate callback of the same class, which converts it
 *   to radians.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1774B8; 6 USA placements
 */

/* USA LEVEL_01.REL:0x1774B8, 356 bytes, 6 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 372 bytes; 83 differing words by position, 33 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the first loop: retail loads the sweep of the orbit before the
 * entry jump and keeps three constants inside the loop, this source moves them out. A
 * compare of the angle with the sweep whose result nobody reads makes the body exact, but
 * retail shows no instruction of it (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x1774B8 -- FlyingCarLightweightOrbit update: ages the object and, on its first run, spreads the cars along the orbit. */
typedef struct {
    float speed;
    char pad_04[0x28];
    unsigned int car_count;
    float spacing;
} Settings;

typedef struct {
    float sweep;
} Orbit;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Orbit *orbit;
    char pad_5C[0x14];
    float age;
} Object;

extern int func_1768B8(Object *object, float angle);

void func_1774B8(Object *object)
{
    Settings *settings = object->settings;
    Orbit *orbit = object->orbit;
    float angle;

    object->age += 1.0f;
    switch (object->state) {
    case 0:
        break;
    case 1:
        if (settings->car_count == 0) {
            for (angle = 0.0f; angle < orbit->sweep; angle += settings->spacing * (settings->speed * 3.1415927410125732f / 180.0f * 0.03333333507180214f)) {
                if (!func_1768B8(object, angle)) {
                    break;
                }
            }
        } else {
            for (angle = 0.0f; angle < orbit->sweep; angle += orbit->sweep / (float)settings->car_count) {
                if (!func_1768B8(object, angle)) {
                    break;
                }
            }
        }
        object->state = 0;
        break;
    }
}
