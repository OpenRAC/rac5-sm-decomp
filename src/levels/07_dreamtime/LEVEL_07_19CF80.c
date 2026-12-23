/* RAC5 role
 * Symbol: func_19CF80
 * Name: GetCenterPoints
 * Kind: inferred
 * Subsystem: Objects / Bounds
 * Confidence: medium
 * Behavior: Computes the middle of the bounding box of an object and copies
 *   it to a second point. Returns 1 when the object has bounds, otherwise 0.
 * Evidence: func_084680 writes the middle of the box and returns whether the
 *   object has bounds. No direct caller is known, so the function is reached
 *   through a table; the purpose of the two points is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19CF80; 32 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x19CF80 */
typedef struct {
    float x;
    float y;
    float z;
} V3;

extern int func_084680(V3 *a0, int a1);

int func_19CF80(V3 *src, V3 *dst, int arg)
{
    int r = func_084680(src, arg);

    if (r != 0) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return r;
}
