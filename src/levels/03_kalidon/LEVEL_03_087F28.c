/* RAC5 role
 * Symbol: func_087F28
 * Name: StickByteToAxis
 * Kind: descriptive
 * Subsystem: Input / Controllers
 * Confidence: high
 * Behavior: Turns the byte of a controller stick into an axis value with
 *   func_087F48 and a dead zone of 0x40.
 * Evidence: func_087F48 maps 0 to 255 onto -1 to 1, returns 0 inside the
 *   dead zone and scales the rest back to the full range. The controller
 *   update passes the four stick bytes of each port and stores the results as
 *   axis values.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x087F28; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x087F28 */
extern float func_087F48(int value, int limit);

float func_087F28(int value)
{
    return func_087F48(value, 0x40);
}
