/* RAC5 role
 * Symbol: func_0824D8
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_0822C8 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0824D8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0824D8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0822C8(Vec3 *src, int arg);

int func_0824D8(Vec3 *src, Vec3 *dst, int arg)
{
    if (func_0822C8(src, arg) == 0)
        return 0;
    *dst = *src;
    return 1;
}
