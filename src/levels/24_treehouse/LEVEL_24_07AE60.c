/* RAC5 role
 * Symbol: func_07AE60
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_07AE90, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_07AE90 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x07AE60; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:07AE60 -- runs func_07AE90 then sets the float at 0xC of
   the second argument to one. */
typedef struct {
    char pad_00[0xC];
    float f_0C;
} Inner;

extern void func_07AE90(void *, Inner *, int follow, int drift);

void func_07AE60(void *a0, Inner *a1, int follow, int drift)
{
    func_07AE90(a0, a1, follow, drift);
    a1->f_0C = 1.0f;
}
