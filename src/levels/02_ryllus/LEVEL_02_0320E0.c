/* RAC5 role
 * Symbol: func_0320E0
 * Name: RunPathContactShapes
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Passes the contact shape set of a path record, stored at 0x18,
 *   with a direction, a position and a hit point to func_0359C8. Returns
 *   nothing.
 * Evidence: func_0359C8 walks the shapes of the set and replaces the
 *   direction when the position lies inside one of them. Two movement steps
 *   call this function after they have moved an actor. The use of the last
 *   argument is not established, because it is only handed on to the test of
 *   one shape kind.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0320E0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0320E0 */
extern void func_0359C8(void *set, float *direction, float *position, float *hit);

void func_0320E0(char *item, float *direction, float *position, float *hit)
{
    func_0359C8(*(void **)(item + 0x18), direction, position, hit);
}
