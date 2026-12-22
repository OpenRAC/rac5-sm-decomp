/* RAC5 role
 * Symbol: func_058558
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_058708 for the given object.
 * Evidence: This function adds no work of its own. func_058708 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x058558; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x058558 */
extern void func_058708(void *object);

void func_058558(void *object) {
    func_058708(object);
}
