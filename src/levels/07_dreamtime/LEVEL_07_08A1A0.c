/* RAC5 role
 * Symbol: func_08A1A0
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_08A1C0 and a dead zone of 0x40.
 * Evidence: func_08A1C0 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x08A1A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x08A1A0 */
extern float func_08A1C0(int value, int limit);

float func_08A1A0(int value)
{
    return func_08A1C0(value, 0x40);
}
