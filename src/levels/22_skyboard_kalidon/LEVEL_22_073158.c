/* RAC5 role
 * Symbol: func_073158
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_073188, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_073188 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x073158; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x073158 -- runs the node's own init and arms its timer. */
typedef struct {
    char pad_00[0x0C];
    float f_0C;
} Node;

extern void func_073188(int, Node *, int follow, int drift);

void func_073158(int a0, Node *a1, int follow, int drift)
{
    func_073188(a0, a1, follow, drift);
    a1->f_0C = 1.0f;
}
