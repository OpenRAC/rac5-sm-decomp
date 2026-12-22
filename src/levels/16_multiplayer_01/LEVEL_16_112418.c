/* RAC5 role
 * Symbol: func_112418
 * Name: ResetSharedEffect
 * Kind: inferred
 * Subsystem: Effects / Reset
 * Confidence: medium
 * Behavior: Resets one global effect record with func_0E6868. The argument,
 *   the player in the known caller, is not read.
 * Evidence: func_0E6868 clears the scalar and color interpolation of an
 *   effect record, and the record is D_001B4BD0. The player reset function
 *   calls this function with the player after the reset functions of the
 *   player parts. Which effect the record drives is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x112418; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x112418 */
extern char D_001B4BD0[];
extern void func_0E6868(void *value);

void func_112418(void *unused) {
    func_0E6868(D_001B4BD0);
}
