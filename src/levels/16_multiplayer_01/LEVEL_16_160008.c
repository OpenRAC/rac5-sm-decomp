/* RAC5 role
 * Symbol: func_160008
 * Name: UpdateTimedShot
 * Kind: inferred
 * Subsystem: Multiplayer / Weapons
 * Confidence: medium
 * Behavior: Message handler of a timed object. Lowers the remaining time by
 *   the frame time. Message 10 changes to state 11 and returns 0. When the
 *   time is over it shuts the object down and returns 3. Otherwise it sets a
 *   flag byte, changes to state 8 when a second timer is above 4 and returns
 *   0.
 * Evidence: func_160758 receives the object, the old and the new state, and
 *   func_06F940 shuts an object down. What the object is and what the states
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x160008; one complete USA placement
 */

/* LEVEL_16.REL:0x160008 */
typedef struct {
    char pad00[0x9C];
    float timer;
    char padA0[0x14];
    float timer2;
    char padB8[0x15];
    unsigned char armed;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char phase;
    char pad46[0x12];
    State *state;
} Obj;

extern void func_160758(Obj *object, int kind, int code);
extern void func_06F940(Obj *object, int flag);

int func_160008(Obj *object, int event, float dt)
{
    State *state = object->state;
    float t;

    t = state->timer - dt;
    state->timer = t;
    if (event == 10) {
        func_160758(object, object->phase, 0xB);
        return 0;
    }
    if (t <= 0.0f) {
        func_06F940(object, 1);
        return 3;
    }
    state->armed = 1;
    if (4.0f < state->timer2) {
        func_160758(object, object->phase, 8);
    }
    return 0;
}
