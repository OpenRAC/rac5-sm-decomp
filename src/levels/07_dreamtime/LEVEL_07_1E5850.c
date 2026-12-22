/* RAC5 role
 * Symbol: func_1E5850
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1EE170
 *   and the second with func_1EE5C8, registers the effect under the given
 *   packed id with func_1EE638 and returns its index.
 * Evidence: func_1EE170 prepares the key times and slopes of a curve and
 *   func_1EE5C8 squares two range values. func_1EE638 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1E5850; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1E5850 */
extern void func_1EE170(void *);
extern void func_1EE5C8(void *);
extern int func_1EE638(unsigned int, void *);

int func_1E5850(unsigned int first, char *second, char *third, void *fourth)
{
    func_1EE170(second);
    func_1EE5C8(third);
    return func_1EE638(first, fourth);
}
