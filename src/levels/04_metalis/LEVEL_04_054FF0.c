/* RAC5 role
 * Symbol: func_054FF0
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_0551A0 for the given object.
 * Evidence: This function adds no work of its own. func_0551A0 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x054FF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x054FF0 */
extern void func_0551A0(void *object);

void func_054FF0(void *object) {
    func_0551A0(object);
}
