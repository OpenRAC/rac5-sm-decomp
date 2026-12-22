/* RAC5 role
 * Symbol: func_1BF800
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1C8120
 *   and the second with func_1C8578, registers the effect under the given
 *   packed id with func_1C85E8 and returns its index.
 * Evidence: func_1C8120 prepares the key times and slopes of a curve and
 *   func_1C8578 squares two range values. func_1C85E8 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1BF800; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1BF800 */
extern void func_1C8120(void *);
extern void func_1C8578(void *);
extern int func_1C85E8(unsigned int, void *);

int func_1BF800(unsigned int first, char *second, char *third, void *fourth)
{
    func_1C8120(second);
    func_1C8578(third);
    return func_1C85E8(first, fourth);
}
