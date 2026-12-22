/* RAC5 role
 * Symbol: func_04FEE0
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_050090 for the given object.
 * Evidence: This function adds no work of its own. func_050090 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x04FEE0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x04FEE0 */
extern void func_050090(void *object);

void func_04FEE0(void *object) {
    func_050090(object);
}
