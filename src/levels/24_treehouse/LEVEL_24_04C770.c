/* RAC5 role
 * Symbol: func_04C770
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04C920 for the given object.
 * Evidence: This function adds no work of its own. func_04C920 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x04C770; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x04C770 */
extern void func_04C920(void *object);

void func_04C770(void *object) {
    func_04C920(object);
}
