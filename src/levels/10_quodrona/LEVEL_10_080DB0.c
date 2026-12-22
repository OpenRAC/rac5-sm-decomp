/* RAC5 role
 * Symbol: func_080DB0
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_080DE0, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_080DE0 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x080DB0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10:080DB0 -- runs the level's routine and arms the tail slot. */
extern void func_080DE0(void *, char *, int follow, int drift);
void func_080DB0(void *a0, char *a1, int follow, int drift)
{
    func_080DE0(a0, a1, follow, drift);
    *(float *)(a1 + 0xC) = 1.0f;
}
