/* RAC5 role
 * Symbol: func_179400
 * Name: CountObjectsInRadius
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: medium
 * Behavior: Returns the number of objects, at most 32, within a radius of
 *   the given object. The found objects are written to a local list that is
 *   not used further.
 * Evidence: func_01CD48 collects objects around a point and returns their
 *   number; the point is the position at 0x30 of the record and the filters
 *   are the fixed values 0x129 and 0x101. One update function tests the result
 *   for a proximity check.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x179400; 24 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x179400 */
extern int func_01CD48(void *out, int max, void *position, int include, int exclude, int kinds, int shape, float radius);

int func_179400(char *record, float radius)
{
    char scratch[128];
    return func_01CD48(scratch, 0x20, record + 0x30, 0x129, 0x101, 2, 1, radius);
}
