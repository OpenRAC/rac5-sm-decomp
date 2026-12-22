/* RAC5 role
 * Symbol: func_073410
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_073440, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_073440 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x073410; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x073410 */
typedef struct {
    char pad[0x0C];
    float f0C;
} S;

void func_073440(void *, S *, int follow, int drift);

void func_073410(void *a0, S *a1, int follow, int drift)
{
    func_073440(a0, a1, follow, drift);
    a1->f0C = 1.0f;
}
