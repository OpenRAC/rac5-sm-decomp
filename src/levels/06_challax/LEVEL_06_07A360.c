/* RAC5 role
 * Symbol: func_07A360
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_07A390, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_07A390 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x07A360; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_06:0x07A360 -- calls the routine then flags the record alive. */
typedef struct {
    char pad[0x0C];
    float f_0C;
} Sub;

extern void func_07A390(int, Sub *, int follow, int drift);

void func_07A360(int a0, Sub *a1, int follow, int drift)
{
    func_07A390(a0, a1, follow, drift);
    a1->f_0C = 1.0f;
}
