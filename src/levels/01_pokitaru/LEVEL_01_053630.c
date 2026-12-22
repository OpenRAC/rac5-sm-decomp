/* RAC5 role
 * Symbol: func_053630
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_0537E0 for the given object.
 * Evidence: This function adds no work of its own. func_0537E0 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x053630; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x053630 */
extern void func_0537E0(void *object);

void func_053630(void *object) {
    func_0537E0(object);
}
