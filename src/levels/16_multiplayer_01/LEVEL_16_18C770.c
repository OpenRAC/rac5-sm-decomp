/* RAC5 role
 * Symbol: func_18C770
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_190EE0
 *   and the second with func_191338, registers the effect under the given
 *   packed id with func_1913A8 and returns its index.
 * Evidence: func_190EE0 prepares the key times and slopes of a curve and
 *   func_191338 squares two range values. func_1913A8 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x18C770; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x18C770 */
extern void func_190EE0(void *);
extern void func_191338(void *);
extern int func_1913A8(unsigned int, void *);

int func_18C770(unsigned int first, char *second, char *third, void *fourth)
{
    func_190EE0(second);
    func_191338(third);
    return func_1913A8(first, fourth);
}
