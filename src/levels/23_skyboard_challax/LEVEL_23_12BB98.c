/* RAC5 role
 * Symbol: func_12BB98
 * Name: FindNearestObjectAndDistance
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: high
 * Behavior: Finds the nearest object within a radius of a point with
 *   func_01B328 and fixed filters. When an object is found and an output is
 *   given, stores the distance between the point and the object position
 *   there. Returns the object or null.
 * Evidence: func_01B328 returns the nearest candidate inside the radius, and
 *   the position it compares is at +0x30. The caller loads the radius into the
 *   first float register, and it passes on unchanged. The filter values 0x529
 *   and 0x101 and the fifth argument, which func_01B328 does not read, are not
 *   documented.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x12BB98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x12BB98 */
extern char *func_01B328(void *, int, int, int, int, float);
extern float sqrtf(float);

char *func_12BB98(float *origin, float *distance, float radius)
{
    char *found = func_01B328(origin, 0x529, 0x101, 2, 1, radius);
    float *position;
    float dx;
    float dy;
    float dz;

    if (found == 0)
        return 0;
    if (distance == 0)
        return found;
    position = (float *)(found + 0x30);
    dx = position[0] - origin[0];
    dy = position[1] - origin[1];
    dz = position[2] - origin[2];
    *distance = sqrtf(dx * dx + dy * dy + dz * dz);
    return found;
}
