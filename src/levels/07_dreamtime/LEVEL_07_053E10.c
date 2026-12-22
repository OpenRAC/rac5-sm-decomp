/* RAC5 role
 * Symbol: func_053E10
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_053FC0 for the given object.
 * Evidence: This function adds no work of its own. func_053FC0 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x053E10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x053E10 */
extern void func_053FC0(void *object);

void func_053E10(void *object) {
    func_053FC0(object);
}
