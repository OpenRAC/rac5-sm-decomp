/* RAC5 role
 * Symbol: func_0828E8
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_082918, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_082918 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0828E8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0828E8 -- runs func_082918 on the record, then parks 1.0 at
   +0xC of the second argument. */
typedef struct {
    unsigned char pad0[0xC];
    float v_C;
} Obj;

extern void func_082918(void *, Obj *, int follow, int drift);

void func_0828E8(void *a0, Obj *a1, int follow, int drift)
{
    func_082918(a0, a1, follow, drift);
    a1->v_C = 1.0f;
}
