/* RAC5 role
 * Symbol: func_02E840
 * Name: RunPathContactShapes
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Passes the contact shape set of a path record, stored at 0x18,
 *   with a direction, a position and a hit point to func_02EFF8. Returns
 *   nothing.
 * Evidence: func_02EFF8 walks the shapes of the set and replaces the
 *   direction when the position lies inside one of them. Two movement steps
 *   call this function after they have moved an actor. The use of the last
 *   argument is not established, because it is only handed on to the test of
 *   one shape kind.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x02E840; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x02E840 */
extern void func_02EFF8(void *set, float *direction, float *position, float *hit);

void func_02E840(char *item, float *direction, float *position, float *hit)
{
    func_02EFF8(*(void **)(item + 0x18), direction, position, hit);
}
