/* RAC5 role
 * Symbol: f
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_088720, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_088720 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0886F0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0886F0 */
typedef struct {
    char pad[0xC];
    float v;
} Obj;

extern void func_088720(Obj *, Obj *, int follow, int drift);

void f(Obj *a0, Obj *a1, int follow, int drift)
{
    func_088720(a0, a1, follow, drift);
    a1->v = 1.0f;
}
