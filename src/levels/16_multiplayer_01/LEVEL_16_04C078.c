/* RAC5 role
 * Symbol: func_04C078
 * Name: UpdateHoverMode
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs the per-frame update func_04C228 for the given object.
 * Evidence: This function adds no work of its own. func_04C228 is the update
 *   of a movement mode that steps the height of the object toward a target.
 *   Who calls this function is not seen in the matched code.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x04C078; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x04C078 */
extern void func_04C228(void *object);

void func_04C078(void *object) {
    func_04C228(object);
}
