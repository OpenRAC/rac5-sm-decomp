/* RAC5 role
 * Symbol: func_051EE8
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_052098 for the given object.
 * Evidence: This function adds no work of its own. func_052098 is the update
 *   of a movement mode that keeps the player at a target height. Who calls
 *   this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x051EE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x051EE8 */
extern void func_052098(void *object);

void func_051EE8(void *object) {
    func_052098(object);
}
