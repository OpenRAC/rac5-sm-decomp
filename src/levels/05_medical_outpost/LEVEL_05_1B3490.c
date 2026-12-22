/* RAC5 role
 * Symbol: func_1B3490
 * Name: CountObjectsInRadius
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: medium
 * Behavior: Returns the number of objects, at most 32, within a radius of
 *   the given object. The found objects are written to a local list that is
 *   not used further.
 * Evidence: func_01B980 collects objects around a point and returns their
 *   number; the point is the position at 0x30 of the record and the filters
 *   are the fixed values 0x129 and 0x101. One update function tests the result
 *   for a proximity check.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1B3490; 24 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1B3490 */
extern int func_01B980(void *out, int max, void *position, int include, int exclude, int kinds, int shape, float radius);

int func_1B3490(char *record, float radius)
{
    char scratch[128];
    return func_01B980(scratch, 0x20, record + 0x30, 0x129, 0x101, 2, 1, radius);
}
