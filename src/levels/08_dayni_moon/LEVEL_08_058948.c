/* RAC5 role
 * Symbol: func_058948
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_058AF8 for the given object.
 * Evidence: This function adds no work of its own. func_058AF8 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x058948; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x058948 */
extern void func_058AF8(void *object);

void func_058948(void *object) {
    func_058AF8(object);
}
