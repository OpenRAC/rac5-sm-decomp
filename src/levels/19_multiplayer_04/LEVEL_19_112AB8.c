/* RAC5 role
 * Symbol: func_112AB8
 * Name: ResetSharedEffect
 * Kind: inferred
 * Subsystem: Effects / Reset
 * Confidence: medium
 * Behavior: Resets one global effect record with func_0E55F8. The argument,
 *   the player in the known caller, is not read.
 * Evidence: func_0E55F8 clears the scalar and color interpolation of an
 *   effect record, and the record is D_001B5D50. The player reset function
 *   calls this function with the player after the reset functions of the
 *   player parts. Which effect the record drives is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x112AB8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x112AB8 */
extern char D_001B5D50[];
extern void func_0E55F8(void *value);

void func_112AB8(void *unused) {
    func_0E55F8(D_001B5D50);
}
