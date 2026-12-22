/* RAC5 role
 * Symbol: func_0056D8
 * Name: SubtractViewOffset
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Writes the source point minus a view offset to the destination.
 *   The offset is computed by func_005608 from the third argument and the
 *   scale.
 * Evidence: func_005608 combines the given vector with the forward axis of
 *   the camera, each times a stored length and the scale. The camera functions
 *   pass a point, a base point, a direction and a scale.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0056D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0056D8 */
extern void func_005608(float *out, float *in, float s);

void func_0056D8(float *out, float *in, void *a2, float s)
{
    float v[3];

    func_005608((float *)(v), (float *)(a2), s);
    out[0] = in[0] - v[0];
    out[1] = in[1] - v[1];
    out[2] = in[2] - v[2];
}
