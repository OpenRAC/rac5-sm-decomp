/* RAC5 role
 * Symbol: func_2183F0
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_223160
 *   and the second with func_2235B8, registers the effect under the given
 *   packed id with func_223628 and returns its index.
 * Evidence: func_223160 prepares the key times and slopes of a curve and
 *   func_2235B8 squares two range values. func_223628 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2183F0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2183F0 */
extern void func_223160(void *);
extern void func_2235B8(void *);
extern int func_223628(unsigned int, void *);

int func_2183F0(unsigned int first, char *second, char *third, void *fourth)
{
    func_223160(second);
    func_2235B8(third);
    return func_223628(first, fourth);
}
