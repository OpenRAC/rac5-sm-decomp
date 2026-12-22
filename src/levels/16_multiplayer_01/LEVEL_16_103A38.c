/* RAC5 role
 * Symbol: func_103A38
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_103688 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_103688
 *   receives it with the axis. func_1044F0 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x103A38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x103A38 */
extern void func_103688(void *a0, float *a1, float v);
extern void func_1044F0(float *out, float *m, float *src);

void func_103A38(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_103688(m, p, angle);
    func_1044F0(dst, m, src);
}
