/* RAC5 role
 * Symbol: func_087050
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_087080, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_087080 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x087050; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x087050 */
typedef struct {
    char pad[0x0C];
    float f0C;
} S;

void func_087080(void *, S *, int follow, int drift);

void func_087050(void *a0, S *a1, int follow, int drift)
{
    func_087080(a0, a1, follow, drift);
    a1->f0C = 1.0f;
}
