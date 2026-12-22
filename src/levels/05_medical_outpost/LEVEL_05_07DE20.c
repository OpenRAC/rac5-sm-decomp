/* RAC5 role
 * Symbol: func_07DE20
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_07DE50, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_07DE50 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x07DE20; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x07DE20 */
extern void func_07DE50(void *, char *, int follow, int drift);

void func_07DE20(void *a0, char *a1, int follow, int drift)
{
    func_07DE50(a0, a1, follow, drift);
    *(float *)(a1 + 0xC) = 1.0f;
}
