/* RAC5 role
 * Symbol: func_0796A8
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_0796C8 and a dead zone of 0x40.
 * Evidence: func_0796C8 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0796A8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0796A8 */
extern float func_0796C8(int value, int limit);

float func_0796A8(int value)
{
    return func_0796C8(value, 0x40);
}
