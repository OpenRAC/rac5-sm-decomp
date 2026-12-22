/* RAC5 role
 * Symbol: func_189508
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1911F8
 *   and the second with func_191650, registers the effect under the given
 *   packed id with func_1916C0 and returns its index.
 * Evidence: func_1911F8 prepares the key times and slopes of a curve and
 *   func_191650 squares two range values. func_1916C0 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x189508; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x189508 */
extern void func_1911F8(void *);
extern void func_191650(void *);
extern int func_1916C0(unsigned int, void *);

int func_189508(unsigned int first, char *second, char *third, void *fourth)
{
    func_1911F8(second);
    func_191650(third);
    return func_1916C0(first, fourth);
}
