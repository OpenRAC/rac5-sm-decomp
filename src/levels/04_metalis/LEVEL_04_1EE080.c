/* RAC5 role
 * Symbol: func_1EE080
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1F7B58
 *   and the second with func_1F7FB0, registers the effect under the given
 *   packed id with func_1F8020 and returns its index.
 * Evidence: func_1F7B58 prepares the key times and slopes of a curve and
 *   func_1F7FB0 squares two range values. func_1F8020 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1EE080; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1EE080 */
extern void func_1F7B58(void *);
extern void func_1F7FB0(void *);
extern int func_1F8020(unsigned int, void *);

int func_1EE080(unsigned int first, char *second, char *third, void *fourth)
{
    func_1F7B58(second);
    func_1F7FB0(third);
    return func_1F8020(first, fourth);
}
