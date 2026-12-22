/* RAC5 role
 * Symbol: func_0448C0
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_044A70 for the given object.
 * Evidence: This function adds no work of its own. func_044A70 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0448C0, LEVEL_21.REL + 0x0448C0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0448C0 */
extern void func_044A70(void *object);

void func_0448C0(void *object) {
    func_044A70(object);
}
