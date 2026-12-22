/* RAC5 role
 * Symbol: func_15E000
 * Name: CountObjectsInRadius
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: medium
 * Behavior: Returns the number of objects, at most 32, within a radius of
 *   the given object. The found objects are written to a local list that is
 *   not used further.
 * Evidence: func_01BA68 collects objects around a point and returns their
 *   number; the point is the position at 0x30 of the record and the filters
 *   are the fixed values 0x129 and 0x101. One update function tests the result
 *   for a proximity check.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x15E000; 24 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x15E000 */
extern int func_01BA68(void *out, int capacity, const void *position, int include, int exclude, float range, int filter, int shape);

int func_15E000(char *record, float range)
{
    char scratch[128];
    return func_01BA68(scratch, 0x20, record + 0x30, 0x129, 0x101, range, 2, 1);
}
