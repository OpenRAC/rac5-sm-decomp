/* RAC5 role
 * Symbol: func_04FD20
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04FED0 for the given object.
 * Evidence: This function adds no work of its own. func_04FED0 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x04FD20; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x04FD20 */
extern void func_04FED0(void *object);

void func_04FD20(void *object) {
    func_04FED0(object);
}
