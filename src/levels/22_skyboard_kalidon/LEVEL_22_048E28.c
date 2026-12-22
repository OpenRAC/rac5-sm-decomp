/* RAC5 role
 * Symbol: func_048E28
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_048FD8 for the given object.
 * Evidence: This function adds no work of its own. func_048FD8 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x048E28; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x048E28 */
extern void func_048FD8(void *object);

void func_048E28(void *object) {
    func_048FD8(object);
}
