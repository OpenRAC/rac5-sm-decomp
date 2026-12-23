/* RAC5 role
 * Symbol: func_199C48
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_07B5F8 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x199C48; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x199C48 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

extern int func_07B5F8(V3 *a0, int a1);

int func_199C48(V3 *src, V3 *dst, int arg)
{
    int r = func_07B5F8(src, arg);

    if (r != 0) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return r;
}
