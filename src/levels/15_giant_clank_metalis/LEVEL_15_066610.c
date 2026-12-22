/* RAC5 role
 * Symbol: func_066610
 * Name: GetObjectBounds
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: high
 * Behavior: Computes the bounding box of an object with func_065AA0. Passes
 *   the two output corners and gives the object as both the source of the
 *   shape and the source of the position. Returns the result of that function.
 * Evidence: The callers pass two corner records and an object, and use the
 *   corners to register the object in a collision grid. The result tells
 *   whether a shape was found.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x066610, LEVEL_21.REL + 0x066610; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x066610 */
extern int func_065AA0(void *, void *, void *, void *);

int func_066610(void *a, void *b, void *c)
{
    return func_065AA0(a, b, c, c);
}
