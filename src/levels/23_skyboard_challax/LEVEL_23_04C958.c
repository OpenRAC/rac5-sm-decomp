/* RAC5 role
 * Symbol: func_04C958
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04CB08 for the given object.
 * Evidence: This function adds no work of its own. func_04CB08 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x04C958; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x04C958 */
extern void func_04CB08(void *object);

void func_04C958(void *object) {
    func_04CB08(object);
}
