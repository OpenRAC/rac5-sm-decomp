/* RAC5 role
 * Symbol: func_14A118
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_088D68 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x14A118; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x14A118 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

extern int func_088D68(V3 *a0, int a1);

int func_14A118(V3 *src, V3 *dst, int arg)
{
    int r = func_088D68(src, arg);

    if (r != 0) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return r;
}
