/* RAC5 role
 * Symbol: func_158E30
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_074F80 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x158E30, LEVEL_16.REL + 0x159F68,
 *   LEVEL_16.REL + 0x168BC8; 7 complete USA placements share this behavior
 */

/* LEVEL_16.REL:0x158E30 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

extern int func_074F80(V3 *a0, int a1);

int func_158E30(V3 *src, V3 *dst, int arg)
{
    int r = func_074F80(src, arg);

    if (r != 0) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return r != 0;
}
