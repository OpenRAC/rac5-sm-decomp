/* RAC5 role
 * Symbol: func_1E9098
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1F4788
 *   and the second with func_1F4BE0, registers the effect under the given
 *   packed id with func_1F4C50 and returns its index.
 * Evidence: func_1F4788 prepares the key times and slopes of a curve and
 *   func_1F4BE0 squares two range values. func_1F4C50 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1E9098; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1E9098 */
extern void func_1F4788(void *);
extern void func_1F4BE0(void *);
extern int func_1F4C50(unsigned int, void *);

int func_1E9098(unsigned int first, char *second, char *third, void *fourth)
{
    func_1F4788(second);
    func_1F4BE0(third);
    return func_1F4C50(first, fourth);
}
