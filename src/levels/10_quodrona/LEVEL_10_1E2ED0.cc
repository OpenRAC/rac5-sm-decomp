/* RAC5 role
 * Symbol: func_1E2ED0
 * Name: CheckActorArea
 * Kind: inferred
 * Subsystem: Actors / Ratchet clone
 * Confidence: medium
 * Behavior: Takes the reference point of func_019910 and replaces its height
 *   with the one of func_0149A8 when the current location equals D_0023EADC.
 *   Returns 0 while the required object is active in state 1, 1 when the point
 *   lies inside the volume of the actor, and otherwise whether one of two
 *   watched objects is in state 7.
 * Evidence: func_084D08 is the point-in-volume test, and the callers in the
 *   RatchetCloneBlaster and RatchetCloneWrench code choose action 10 when this
 *   body returns 0. What the watched objects and state 7 are is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E2ED0; one complete USA placement
 */

/* LEVEL_10.REL:0x1E2ED0 */
typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x64 - 0x46];
    unsigned int flags;
} Moby;

typedef struct {
    char pad00[0x2C];
    void *volume;
    char pad30[0x44 - 0x30];
    Moby *first;
    Moby *second;
    Moby *required;
} LocalState;

typedef struct Obj {
    char pad[0x54];
    LocalState *state;
} Obj;

extern "C" {
extern unsigned int D_0023EADC;
extern void func_019910(float *);
extern unsigned int func_0199C8(void);
extern float func_0149A8(void);
extern int func_084D08(void *, const float *);
int func_1E2ED0(Obj *obj);
}

inline bool IsReady(const Moby *moby)
{
    return (moby->flags & 1) && moby->state == 1;
}

int func_1E2ED0(Obj *obj)
{
    LocalState *state = obj->state;
    float point[3];

    func_019910(point);
    if (func_0199C8() == D_0023EADC)
        point[1] = func_0149A8();
    if (state->required && IsReady(state->required))
        return 0;
    if (func_084D08(state->volume, point))
        return 1;
    return (state->first && state->first->state == 7) || (state->second && state->second->state == 7);
}
