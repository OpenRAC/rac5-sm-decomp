/* RAC5 role
 * Symbol: func_04AB80
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04AD30 for the given object.
 * Evidence: This function adds no work of its own. func_04AD30 is the update
 *   of a movement mode that steps the height of the object toward a target.
 *   Who calls this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x04AB80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x04AB80 */
extern void func_04AD30(void *object);

void func_04AB80(void *object) {
    func_04AD30(object);
}
