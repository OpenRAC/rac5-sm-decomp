/* RAC5 role
 * Symbol: func_1A8A30
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1B0E38
 *   and the second with func_1B1290, registers the effect under the given
 *   packed id with func_1B1300 and returns its index.
 * Evidence: func_1B0E38 prepares the key times and slopes of a curve and
 *   func_1B1290 squares two range values. func_1B1300 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1A8A30; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1A8A30 */
extern void func_1B0E38(void *);
extern void func_1B1290(void *);
extern int func_1B1300(unsigned int, void *);

int func_1A8A30(unsigned int first, char *second, char *third, void *fourth)
{
    func_1B0E38(second);
    func_1B1290(third);
    return func_1B1300(first, fourth);
}
