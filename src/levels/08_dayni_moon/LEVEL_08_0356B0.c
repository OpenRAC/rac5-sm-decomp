/* RAC5 role
 * Symbol: func_0356B0
 * Name: DriveTowardPoint
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Computes the steering and throttle values that bring a driven
 *   actor toward a ground point with func_035350 and passes both to
 *   func_034FD0, which moves the actor. The last two arguments are the x and z
 *   of the point. Returns nothing.
 * Evidence: func_035350 compares the forward direction of the object with
 *   the direction to the point and writes the two values, and func_034FD0
 *   changes the stored speed from the second one. The caller supplies the
 *   point and the settings record; the kind of vehicle is not named here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0356B0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0356B0 */
void func_035350(void *a0, void *a1, float *a2, void *a3, void *a4, float x, float z);
void func_034FD0(void *a0, void *a1, void *a2, float f0, float f1);

void func_0356B0(void *a0, void *a1, void *a2, void *a3, float x, float z)
{
    float v[2];

    func_035350(a0, a1, v, a2, a3, x, z);
    func_034FD0(a0, a1, a2, v[0], v[1]);
}
