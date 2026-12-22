/* RAC5 role
 * Symbol: func_04BAA8
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04BC58 for the given object.
 * Evidence: This function adds no work of its own. func_04BC58 is the update
 *   of a movement mode that steps the height of the object toward a target.
 *   Who calls this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x04BAA8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x04BAA8 */
extern void func_04BC58(void *object);

void func_04BAA8(void *object) {
    func_04BC58(object);
}
