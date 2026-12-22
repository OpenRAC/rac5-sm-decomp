/* RAC5 role
 * Symbol: func_170D40
 * Name: ShockRocketShot_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Shock rocket
 * Confidence: high
 * Behavior: Ends the shot of the shock rocket: resets its three effect
 *   handles with func_144C48 and shuts down the extra object when there is
 *   one.
 * Evidence: The class table names this callback ShockRocketShot::deactivate.
 *   func_06F9A8 calls the release callback of the class and marks the object
 *   as ended.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x170D40; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x170D40 */
typedef struct {
    int w0;
    char *extra;
    char *handle[3];
} State;

typedef struct {
    char pad0[0x58];
    State *state;
} Obj;

extern void func_144C48(char *p);
extern void func_06F9A8(char *p, int on);

void func_170D40(Obj *o)
{
    State *s = o->state;
    unsigned int i;

    for (i = 0; i < 3; i++)
        func_144C48(s->handle[i]);
    if (s->extra != 0)
        func_06F9A8(s->extra, 1);
}
