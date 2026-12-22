/* RAC5 role
 * Symbol: func_08EA00
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_08EA20 and a dead zone of 0x40.
 * Evidence: func_08EA20 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x08EA00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x08EA00 */
extern float func_08EA20(int value, int limit);

float func_08EA00(int value)
{
    return func_08EA20(value, 0x40);
}
