/* RAC5 role
 * Symbol: func_1A8E00
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1B1208
 *   and the second with func_1B1660, registers the effect under the given
 *   packed id with func_1B16D0 and returns its index.
 * Evidence: func_1B1208 prepares the key times and slopes of a curve and
 *   func_1B1660 squares two range values. func_1B16D0 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A8E00; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A8E00 */
extern void func_1B1208(void *);
extern void func_1B1660(void *);
extern int func_1B16D0(unsigned int, void *);

int func_1A8E00(unsigned int first, char *second, char *third, void *fourth)
{
    func_1B1208(second);
    func_1B1660(third);
    return func_1B16D0(first, fourth);
}
