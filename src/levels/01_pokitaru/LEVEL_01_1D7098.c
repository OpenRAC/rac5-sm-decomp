/* RAC5 role
 * Symbol: func_1D7098
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1DF9B8
 *   and the second with func_1DFE10, registers the effect under the given
 *   packed id with func_1DFE80 and returns its index.
 * Evidence: func_1DF9B8 prepares the key times and slopes of a curve and
 *   func_1DFE10 squares two range values. func_1DFE80 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1D7098; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1D7098 */
extern void func_1DF9B8(void *);
extern void func_1DFE10(void *);
extern int func_1DFE80(unsigned int, void *);

int func_1D7098(unsigned int first, char *second, char *third, void *fourth)
{
    func_1DF9B8(second);
    func_1DFE10(third);
    return func_1DFE80(first, fourth);
}
