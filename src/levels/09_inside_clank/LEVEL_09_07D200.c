/* RAC5 role
 * Symbol: func_07D200
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_07D230, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_07D230 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x07D200; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_09:07D200 -- runs the level's routine and arms the tail slot. */
extern void func_07D230(void *, char *, int follow, int drift);
void func_07D200(void *a0, char *a1, int follow, int drift)
{
    func_07D230(a0, a1, follow, drift);
    *(float *)(a1 + 0xC) = 1.0f;
}
