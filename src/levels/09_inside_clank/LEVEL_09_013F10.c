/* RAC5 role
 * Symbol: func_013F10
 * Name: TurnFacingTowardVelocity
 * Kind: inferred
 * Subsystem: Movement / Steering
 * Confidence: medium
 * Behavior: Turns the horizontal facing of an object with func_013AA8, which
 *   receives the x and z of the forward axis and the three other arguments.
 *   Writes the new direction back to the forward axis and rebuilds the side
 *   axis from it with zero height.
 * Evidence: func_013AA8 moves a 2D direction toward a target with one damped
 *   spring per axis and renormalizes it. The forward axis is at 0x20 and the
 *   side axis at the start of the object. That the third argument is a
 *   velocity follows the use inside func_013AA8.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x013F10; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x013F10 */
struct Pair0141D8 {
    float a;
    float b;
};

extern void func_013AA8(float *heading, void *work, const float *velocity, const char *settings);

void func_013F10(char *a0, void *w, float *b, char *tbl)
{
    char *o;
    struct Pair0141D8 buf;
    float *q;
    float t;

    o = a0;
    q = (float *)(o + 0x20);
    t = q[0];
    buf.a = t;
    t = q[2];
    buf.b = t;
    func_013AA8(&buf.a, w, b, tbl);
    q[0] = buf.a;
    q[2] = buf.b;
    *(int *)(o + 0x4) = 0;
    *(float *)o = *(float *)(o + 0x28);
    *(float *)(o + 0x8) = -q[0];
}
