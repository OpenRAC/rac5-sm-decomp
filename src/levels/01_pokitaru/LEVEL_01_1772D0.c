/* RAC5 role
 * Symbol: func_1772D0
 * Name: ActivateFlyingCarOrbit
 * Kind: descriptive
 * Subsystem: Flying cars / Orbit
 * Confidence: high
 * Behavior: Sets flag 0x20 of the object, clears byte 0x77, converts the
 *   start and end angles in the settings from degrees to radians and stores
 *   the start angle and the sweep. For each of the five enable bytes that is
 *   set, looks up one named joint and appends its index to the joint list,
 *   counting only the joints that exist. Halves the period and returns 1.
 * Evidence: The class callback table names this body
 *   FlyingCarLightweightOrbit::activate, and func_082838 returns the index of
 *   the table entry with a given name hash or -1. The five name hashes are not
 *   decoded.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1772D0; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1772D0 */
typedef struct Settings {
    char pad_00[0x2C];
    unsigned int period;
    char pad_30[8];
    float startDegrees;
    float endDegrees;
    unsigned char use[5];
} Settings;

typedef struct Orbit {
    float sweep;
    char pad_04[8];
    float start;
    signed char joints[16];
    int count;
} Orbit;

typedef struct Obj {
    char pad_00[0x54];
    Settings *settings;
    Orbit *orbit;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char b77;
} Obj;

extern int func_082838(void *owner, int key);

static __inline__ void AddJoint(Obj *o, Orbit *orbit, int key)
{
    int joint;

    joint = func_082838(o, key);
    orbit->joints[orbit->count] = joint;
    if ((signed char)joint != -1)
        orbit->count++;
}

#define RADIANS(degrees) (((degrees) * 3.1415927410125732f) / 180.0f)

int func_1772D0(Obj *o)
{
    Settings *settings;
    Orbit *orbit;
    float start;

    o->b77 = 0;
    settings = o->settings;
    o->flags |= 0x20;
    orbit = o->orbit;
    orbit->start = RADIANS(settings->startDegrees);
    orbit->sweep = RADIANS(settings->endDegrees) - orbit->start;
    orbit->count = 0;
    if (settings->use[0] != 0)
        AddJoint(o, orbit, 0x5D537D89);
    if (settings->use[1] != 0)
        AddJoint(o, orbit, 0xD200B95F);
    if (settings->use[2] != 0)
        AddJoint(o, orbit, 0xA50789C9);
    if (settings->use[3] != 0)
        AddJoint(o, orbit, 0x2F1E61FF);
    if (settings->use[4] != 0)
        AddJoint(o, orbit, 0xAC1FC630);
    settings->period >>= 1;
    return 1;
}
