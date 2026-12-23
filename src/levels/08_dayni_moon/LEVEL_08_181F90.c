/* RAC5 role
 * Symbol: func_181F90
 * Name: SetFlingerVehicleActive
 * Kind: descriptive
 * Subsystem: Enemies / Bot flinger vehicle
 * Confidence: medium
 * Behavior: Switches a flinger vehicle on or off. It first calls func_2040B8
 *   with the actor, the switch value and a variant number chosen by the kind
 *   in the settings. When switched on it sets actor flag 0x40000 and creates a
 *   second object with func_1866D0, which it keeps in the state; when that
 *   fails it takes the vehicle down. When switched off it releases two groups
 *   of helper objects, removes the second object, clears its pointer and
 *   clears the flag. Returns nothing.
 * Evidence: LEVEL_08:0x182F40 stores this function as the first callback of
 *   the table that the activate callback of the class EnemyBotFlingerVehicle
 *   registers. func_1866D0 is the accepted routine that creates an object from
 *   a template set. That the second object is the driver is an inference.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x181F90; one complete USA placement
 */

/* LEVEL_08.REL:0x181F90 */
typedef struct {
    int pad_00;
    int kind;
} Settings;

typedef struct Actor Actor;

typedef struct {
    char pad_000[0x150];
    Actor *driver;
} State;

struct Actor {
    char pad_00[0x54];
    Settings *settings;
    State *state;
    char pad_5C[0x08];
    int flags;
};

extern void func_2040B8(Actor *actor, int on, int variant);
extern Actor *func_1866D0(Actor *owner, int kind);
extern void func_0845F8(Actor *actor, int notify);
extern void func_084758(Actor *actor);
extern void func_036658(Actor *actor);
extern void func_036850(Actor *actor);

static inline int GetVariant(int kind)
{
    switch (kind) {
    case 0:
        return 3;
    case 1:
        return 2;
    case 2:
        return 1;
    default:
        return 0;
    }
}

static inline void Remove(Actor *actor)
{
    func_0845F8(actor, 1);
    if (actor->flags & 6) {
        func_084758(actor);
    }
}

void func_181F90(Actor *actor, int on)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    func_2040B8(actor, on, GetVariant(settings->kind));
    if (on) {
        actor->flags |= 0x40000;
        state->driver = func_1866D0(actor, settings->kind);
        if (state->driver == 0) {
            func_0845F8(actor, 1);
        }
    } else {
        func_036658(actor);
        func_036850(actor);
        Remove(state->driver);
        state->driver = 0;
        actor->flags &= ~0x40000;
    }
}
