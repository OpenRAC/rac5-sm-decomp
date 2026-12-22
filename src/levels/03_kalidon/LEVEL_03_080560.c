/* RAC5 role
 * Symbol: func_080560
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_080590, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_080590 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x080560; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03:0x080560 -- runs the setup and then arms the record's level. */
typedef struct {
    char pad0[0xC];
    float f0C;
} Rec;

extern void func_080590(void *, Rec *, int follow, int drift);

void func_080560(void *a0, Rec *a1, int follow, int drift)
{
    func_080590(a0, a1, follow, drift);
    a1->f0C = 1.0f;
}
