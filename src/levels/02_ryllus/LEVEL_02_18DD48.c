/* RAC5 role
 * Symbol: func_18DD48
 * Name: SpreadOrbitCars
 * Kind: descriptive
 * Subsystem: Flying cars / Orbit
 * Confidence: high
 * Behavior: Per-frame update of a flying car orbit. It counts the age of the
 *   object up by one. In state 1 it fills the whole orbit once with cars: it
 *   walks from angle 0 to the sweep and emits one car per step, where the step
 *   is either the spacing in frames times the angular speed or, when a car
 *   count is set, the sweep divided by that count. It stops early when no car
 *   can be emitted and then returns to state 0.
 * Evidence: The class table names this slot
 *   FlyingCarLightweightOrbit::update. func_18D148 emits one element for the
 *   object at an angle and returns 0 when none is left. The sweep is written
 *   by the activate callback of the same class, which converts it to radians.
 *   One marked statement of the source is a guess and has no effect.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18DD48; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x18DD48 */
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

extern int func_18D148(Object *object, float angle);

void func_18DD48(Object *object)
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
                if (!func_18D148(object, angle)) {
                    break;
                }
                /* FAKEMATCH: a test without effect. Retail loads orbit->sweep ahead of this loop and keeps the
                 * constants of the step inside it, which shows one more use of the sweep behind the call; no
                 * instruction of it is left. That it is a comparison with the angle is a guess. */
                if (angle >= orbit->sweep) {
                }
            }
        } else {
            for (angle = 0.0f; angle < orbit->sweep; angle += orbit->sweep / (float)settings->car_count) {
                if (!func_18D148(object, angle)) {
                    break;
                }
            }
        }
        object->state = 0;
        break;
    }
}
