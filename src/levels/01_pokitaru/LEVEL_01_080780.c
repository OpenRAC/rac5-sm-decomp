/* RAC5 role
 * Symbol: func_080780
 * Name: AccumulateHomingStepAsPoint
 * Kind: descriptive
 * Subsystem: Moby / Movement
 * Confidence: high
 * Behavior: Passes its four arguments to func_0807B0, which adds a movement
 *   step to the output vector, then sets the fourth float of that vector to 1.
 * Evidence: The first two arguments are the object and the output vector of
 *   func_0807B0 and the last two are its follow and drift switches. The stored
 *   value at +0x0C completes a position with w equal to 1. No direct caller is
 *   matched yet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x080780; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x080780 -- runs the node's own init and arms its timer. */
typedef struct {
    char pad_00[0x0C];
    float f_0C;
} Node;

extern void func_0807B0(int, Node *, int follow, int drift);

void func_080780(int a0, Node *a1, int follow, int drift)
{
    func_0807B0(a0, a1, follow, drift);
    a1->f_0C = 1.0f;
}
