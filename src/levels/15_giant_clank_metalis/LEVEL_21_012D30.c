/* RAC5 role
 * Symbol: func_012D30
 * Name: MoveOnGround
 * Kind: descriptive
 * Subsystem: Movement / Ground
 * Confidence: high
 * Behavior: Moves a point that stands a given height above the ground by its
 *   velocity. It raises the point by the height, lets func_012C50 add the
 *   velocity and stop at the ground, and lowers the point again. Returns 1
 *   when the point has come to rest on walkable ground, otherwise 0.
 * Evidence: func_012C50 adds gravity to the velocity, moves the point, tests
 *   a sphere with the given height as radius against the world and returns
 *   whether the slope it touched is flat enough. The state functions of the
 *   player and of several enemies test the result to end a fall.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x012D30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x012D30 */
typedef struct {
    float f_00;
    float f_04;
    float f_08;
} Vec;

extern int func_012C50(float *pos, float *vel, int a2, int a3, float dy);

int func_012D30(Vec *a0, float *vel, int a2, int a3, float a, float b)
{
    float v[4];
    int grounded;

    v[0] = a0->f_00;
    v[1] = a0->f_04 + a;
    v[2] = a0->f_08;
    v[3] = a;
    grounded = func_012C50(v, vel, a2, a3, b);
    a0->f_00 = v[0];
    a0->f_04 = v[1] - a;
    a0->f_08 = v[2];
    return grounded;
}
