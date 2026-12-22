/* RAC5 role
 * Symbol: func_06C7B0
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_06C7D0 and a dead zone of 0x40.
 * Evidence: func_06C7D0 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x06C7B0, LEVEL_21.REL + 0x06C7B0; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x06C7B0 */
extern float func_06C7D0(int value, int limit);

float func_06C7B0(int value)
{
    return func_06C7D0(value, 0x40);
}
