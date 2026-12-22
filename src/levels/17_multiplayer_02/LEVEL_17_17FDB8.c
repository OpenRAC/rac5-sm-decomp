/* RAC5 role
 * Symbol: func_17FDB8
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_184528
 *   and the second with func_184980, registers the effect under the given
 *   packed id with func_1849F0 and returns its index.
 * Evidence: func_184528 prepares the key times and slopes of a curve and
 *   func_184980 squares two range values. func_1849F0 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x17FDB8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x17FDB8 */
extern void func_184528(void *);
extern void func_184980(void *);
extern int func_1849F0(unsigned int, void *);

int func_17FDB8(unsigned int first, char *second, char *third, void *fourth)
{
    func_184528(second);
    func_184980(third);
    return func_1849F0(first, fourth);
}
