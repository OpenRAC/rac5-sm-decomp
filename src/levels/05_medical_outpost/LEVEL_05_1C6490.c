/* RAC5 role
 * Symbol: func_1C6490
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1CEDB0
 *   and the second with func_1CF208, registers the effect under the given
 *   packed id with func_1CF278 and returns its index.
 * Evidence: func_1CEDB0 prepares the key times and slopes of a curve and
 *   func_1CF208 squares two range values. func_1CF278 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C6490; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C6490 */
extern void func_1CEDB0(void *);
extern void func_1CF208(void *);
extern int func_1CF278(unsigned int, void *);

int func_1C6490(unsigned int first, char *second, char *third, void *fourth)
{
    func_1CEDB0(second);
    func_1CF208(third);
    return func_1CF278(first, fourth);
}
