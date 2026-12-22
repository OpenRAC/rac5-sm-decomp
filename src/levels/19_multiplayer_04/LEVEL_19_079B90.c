/* RAC5 role
 * Symbol: func_079B90
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_079BB0 and a dead zone of 0x40.
 * Evidence: func_079BB0 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x079B90; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x079B90 */
extern float func_079BB0(int value, int limit);

float func_079B90(int value)
{
    return func_079BB0(value, 0x40);
}
