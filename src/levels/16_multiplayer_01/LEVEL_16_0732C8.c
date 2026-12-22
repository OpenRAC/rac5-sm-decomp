/* RAC5 role
 * Symbol: func_0732C8
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_0732F8, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_0732F8 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0732C8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16:0x0732C8 -- prepare le tour puis pose le facteur +0xC du
   second objet a 1.0. */

extern void func_0732F8(void *, char *, int follow, int drift);

void func_0732C8(void *a0, char *a1, int follow, int drift)
{
    func_0732F8(a0, a1, follow, drift);
    *(float *)(a1 + 0xC) = 1.0f;
}
