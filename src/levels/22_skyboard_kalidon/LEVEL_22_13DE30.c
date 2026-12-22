/* RAC5 role
 * Symbol: func_13DE30
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1416E8
 *   and the second with func_141B40, registers the effect under the given
 *   packed id with func_141BB0 and returns its index.
 * Evidence: func_1416E8 prepares the key times and slopes of a curve and
 *   func_141B40 squares two range values. func_141BB0 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x13DE30; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x13DE30 */
extern void func_1416E8(void *);
extern void func_141B40(void *);
extern int func_141BB0(unsigned int, void *);

int func_13DE30(unsigned int first, char *second, char *third, void *fourth)
{
    func_1416E8(second);
    func_141B40(third);
    return func_141BB0(first, fourth);
}
