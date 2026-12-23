/* RAC5 role
 * Symbol: func_07C308
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_07C0F8 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x07C308; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x07C308 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern int func_07C0F8(Vec3 *src, int arg);

int func_07C308(Vec3 *src, Vec3 *dst, int arg)
{
    if (func_07C0F8(src, arg) == 0)
        return 0;
    *dst = *src;
    return 1;
}
