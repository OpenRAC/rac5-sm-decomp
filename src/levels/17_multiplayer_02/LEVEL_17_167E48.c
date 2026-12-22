/* RAC5 role
 * Symbol: func_167E48
 * Name: ShockRocketShot_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Shock rocket
 * Confidence: high
 * Behavior: Ends the shot of the shock rocket: resets its three effect
 *   handles with func_1437E0 and shuts down the extra object when there is
 *   one.
 * Evidence: The class table names this callback ShockRocketShot::deactivate.
 *   func_06FF78 calls the release callback of the class and marks the object
 *   as ended.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x167E48; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x167E48 */
typedef struct {
    int w0;
    char *extra;
    char *handle[3];
} State;

typedef struct {
    char pad0[0x58];
    State *state;
} Obj;

extern void func_1437E0(char *p);
extern void func_06FF78(char *p, int on);

void func_167E48(Obj *o)
{
    State *s = o->state;
    unsigned int i;

    for (i = 0; i < 3; i++)
        func_1437E0(s->handle[i]);
    if (s->extra != 0)
        func_06FF78(s->extra, 1);
}
