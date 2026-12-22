/* RAC5 role
 * Symbol: func_032438
 * Name: DriveTowardPoint
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Computes the steering and throttle values that bring a driven
 *   actor toward a ground point with func_0320D8 and passes both to
 *   func_031D58, which moves the actor. The last two arguments are the x and z
 *   of the point. Returns nothing.
 * Evidence: func_0320D8 compares the forward direction of the object with
 *   the direction to the point and writes the two values, and func_031D58
 *   changes the stored speed from the second one. The caller supplies the
 *   point and the settings record; the kind of vehicle is not named here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x032438; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x032438 */
extern void func_0320D8(void *a0, void *a1, float *buf, void *a2, void *a3, float x, float z);
extern void func_031D58(void *a0, void *a1, void *a2, float f12, float f13);

void func_032438(void *a0, void *a1, void *a2, void *a3, float x, float z)
{
    float buf[2];

    func_0320D8(a0, a1, buf, a2, a3, x, z);
    func_031D58(a0, a1, a2, buf[0], buf[1]);
}
