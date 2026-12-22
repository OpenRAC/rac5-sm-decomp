/* RAC5 role
 * Symbol: func_072978
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_0729A8, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_0729A8 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x072978; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x072978 */
typedef struct {
    char pad[0xC];
    float f0C;
} S;

void func_0729A8(void *, S *, int follow, int drift);

void func_072978(void *a0, S *b, int follow, int drift)
{
    func_0729A8(a0, b, follow, drift);
    b->f0C = 1.0f;
}
