/* RAC5 role
 * Symbol: func_051AA0
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_051C50 for the given object.
 * Evidence: This function adds no work of its own. func_051C50 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x051AA0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x051AA0 */
extern void func_051C50(void *object);

void func_051AA0(void *object) {
    func_051C50(object);
}
