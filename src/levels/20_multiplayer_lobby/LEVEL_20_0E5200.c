/* RAC5 role
 * Symbol: func_0E5200
 * Name: ResetSharedEffect
 * Kind: inferred
 * Subsystem: Effects / Reset
 * Confidence: medium
 * Behavior: Resets one global effect record with func_0C5608. The argument,
 *   the player in the known caller, is not read.
 * Evidence: func_0C5608 clears the scalar and color interpolation of an
 *   effect record, and the record is D_00117290. The player reset function
 *   calls this function with the player after the reset functions of the
 *   player parts. Which effect the record drives is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E5200; one complete USA placement
 */

/* LEVEL_20.REL:0x0E5200 */
extern char D_00117290[];
extern void func_0C5608(void *value);

void func_0E5200(void *unused) {
    func_0C5608(D_00117290);
}
