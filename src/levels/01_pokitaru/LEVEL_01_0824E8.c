/* RAC5 role
 * Symbol: func_0824E8
 * Name: GetBoundsCenter
 * Kind: descriptive
 * Subsystem: Objects / Bounds
 * Confidence: high
 * Behavior: Computes the middle of the bounding box of an object. Returns 1
 *   when the object has bounds and the point was written, otherwise 0.
 * Evidence: func_081D90 writes the two opposite corners of the box and
 *   returns whether it could. Many callers use the result as a condition, for
 *   example LEVEL_01:0x0826F8.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0824E8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0824E8 */
extern int func_081D90(float *first, float *second, void *source);

int func_0824E8(float *out, void *source)
{
    float first[4];
    float second[4];
    int found;

    found = func_081D90(first, second, source) != 0;
    if (found) {
        out[0] = (first[0] + second[0]) * 0.5f;
        out[1] = (first[1] + second[1]) * 0.5f;
        out[2] = (first[2] + second[2]) * 0.5f;
    }
    return found;
}
