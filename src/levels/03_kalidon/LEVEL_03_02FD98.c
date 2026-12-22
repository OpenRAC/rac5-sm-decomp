/* RAC5 role
 * Symbol: func_02FD98
 * Name: MoveByPathMode
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Moves an actor by one step according to the mode byte at 0x29 of
 *   the path record. Modes 0 and 3 use func_030008 and mode 1 uses
 *   func_0303A0; both receive all six arguments and their result is returned.
 *   Mode 2 changes to mode 1 once the value of func_07C888 for the actor
 *   reaches the limit at 0x28 of the settings, and returns 1. Any other mode
 *   returns -1.
 * Evidence: func_030008 is the corridor step and func_0303A0 the step that
 *   falls toward a goal point and settles on the ground. That mode 2 waits for
 *   an animation is inferred from the comparison only.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x02FD98; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x02FD98 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern int func_030008(void *o, void *actor, Vec3 *offset, float *other, unsigned int flags, float amount);
extern int func_0303A0(void *o, void *actor, Vec3 *offset, float *other, unsigned int flags, float amount);
extern float func_07C888(void *a0);

unsigned int func_02FD98(void *out, void *actor, Vec3 *offset, float *other, unsigned int flags, float amount)
{
    char *o = (char *)out;
    unsigned int m;
    float v;

    m = (unsigned char)o[0x29];
    if (m == 0 || m == 3) {
        return func_030008(o, actor, offset, other, flags, amount);
    }
    if (m == 1) {
        return func_0303A0(o, actor, offset, other, flags, amount);
    }
    if (m == 2) {
        v = func_07C888(actor);
        if (other[0x28 / 4] <= v) {
            o[0x29] = 1;
        }
        return 1;
    }
    return -1;
}
