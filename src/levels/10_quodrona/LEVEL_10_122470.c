/* RAC5 role
 * Symbol: func_122470
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_122030 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_122030
 *   receives it with the axis. func_123D68 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x122470; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x122470 */
extern void func_122030(void *a0, float *a1, float v);
extern void func_123D68(float *out, float *m, float *src);

void func_122470(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_122030(m, p, angle);
    func_123D68(dst, m, src);
}
