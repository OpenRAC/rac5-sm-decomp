/* RAC5 role
 * Symbol: func_0456A0
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_045850 for the given object.
 * Evidence: This function adds no work of its own. func_045850 is the update
 *   of a movement mode that steps the height of the object toward a target.
 *   Who calls this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0456A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0456A0 */
extern void func_045850(void *object);

void func_0456A0(void *object) {
    func_045850(object);
}
