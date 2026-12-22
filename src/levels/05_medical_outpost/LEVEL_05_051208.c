/* RAC5 role
 * Symbol: func_051208
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_0513B8 for the given object.
 * Evidence: This function adds no work of its own. func_0513B8 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x051208; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x051208 */
extern void func_0513B8(void *object);

void func_051208(void *object) {
    func_0513B8(object);
}
