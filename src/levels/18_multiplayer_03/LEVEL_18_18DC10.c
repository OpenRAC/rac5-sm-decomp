/* RAC5 role
 * Symbol: func_18DC10
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_192380
 *   and the second with func_1927D8, registers the effect under the given
 *   packed id with func_192848 and returns its index.
 * Evidence: func_192380 prepares the key times and slopes of a curve and
 *   func_1927D8 squares two range values. func_192848 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x18DC10; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x18DC10 */
extern void func_192380(void *);
extern void func_1927D8(void *);
extern int func_192848(unsigned int, void *);

int func_18DC10(unsigned int first, char *second, char *third, void *fourth)
{
    func_192380(second);
    func_1927D8(third);
    return func_192848(first, fourth);
}
