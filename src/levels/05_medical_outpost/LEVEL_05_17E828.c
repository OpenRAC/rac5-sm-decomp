/* RAC5 role
 * Symbol: func_17E828
 * Name: GetPointBounds
 * Kind: descriptive
 * Subsystem: Collision / Object bounds
 * Confidence: high
 * Behavior: Writes the center of an object to both corners of its bounding
 *   box, so that the box is one point. Returns what the center's function
 *   returns: whether the object has a center.
 * Evidence: func_07FBB8 writes the center and returns 0 or 1. The address is
 *   in the slot of a class record whose other functions compute an object's
 *   box, and LEVEL_05:0x07FC38, which calls the slot, reads the result as the
 *   number of places the object needs in the grid.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17E828; one complete USA placement
 */

/* LEVEL_05.REL:0x17E828 */
extern int func_07FBB8(float *out, void *source);

int func_17E828(float *first, float *second, void *source)
{
    float vector[3];
    float x, y, z;
    int found;

    found = func_07FBB8(vector, source);
    x = vector[0];
    y = vector[1];
    z = vector[2];
    first[0] = x;
    first[1] = y;
    first[2] = z;
    second[1] = y;
    second[0] = x;
    second[2] = z;
    return found;
}
