/* RAC5 role
 * Symbol: func_1C48E0
 * Name: RegisterKeyedEffect
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Prepares two records of an effect, the first with func_1CD200
 *   and the second with func_1CD658, registers the effect under the given
 *   packed id with func_1CD6C8 and returns its index.
 * Evidence: func_1CD200 prepares the key times and slopes of a curve and
 *   func_1CD658 squares two range values. func_1CD6C8 builds a key from the id
 *   and the last argument and returns the index of the cached record. The
 *   callers store the result. One caller passes a function as the last
 *   argument, the others pass 0.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1C48E0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1C48E0 */
extern void func_1CD200(void *);
extern void func_1CD658(void *);
extern int func_1CD6C8(unsigned int, void *);

int func_1C48E0(unsigned int first, char *second, char *third, void *fourth)
{
    func_1CD200(second);
    func_1CD658(third);
    return func_1CD6C8(first, fourth);
}
