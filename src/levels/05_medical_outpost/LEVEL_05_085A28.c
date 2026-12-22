/* RAC5 role
 * Symbol: func_085A28
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_085A48 and a dead zone of 0x40.
 * Evidence: func_085A48 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x085A28; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x085A28 */
extern float func_085A48(int value, int limit);

float func_085A28(int value)
{
    return func_085A48(value, 0x40);
}
