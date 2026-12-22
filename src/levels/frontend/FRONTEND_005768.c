/* RAC5 role
 * Symbol: func_005768
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_005788 and a dead zone of 0x40.
 * Evidence: func_005788 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x005768; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x005768 */
extern float func_005788(int value, int limit);

float func_005768(int value)
{
    return func_005788(value, 0x40);
}
