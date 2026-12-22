/* RAC5 role
 * Symbol: func_1DCCA8
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1E7310
 *   and the second with func_1E7768, registers the effect under the given
 *   packed id with func_1E77D8 and returns its index.
 * Evidence: func_1E7310 prepares the key times and slopes of a curve and
 *   func_1E7768 squares two range values. func_1E77D8 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1DCCA8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1DCCA8 */
extern void func_1E7310(void *);
extern void func_1E7768(void *);
extern int func_1E77D8(unsigned int, void *);

int func_1DCCA8(unsigned int first, char *second, char *third, void *fourth)
{
    func_1E7310(second);
    func_1E7768(third);
    return func_1E77D8(first, fourth);
}
