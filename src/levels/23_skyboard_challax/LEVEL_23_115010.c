/* RAC5 role
 * Symbol: func_115010
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_114BD0 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_114BD0
 *   receives it with the axis. func_116B28 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x115010; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x115010 */
extern void func_114BD0(void *a0, float *a1, float v);
extern void func_116B28(float *out, float *m, float *src);

void func_115010(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_114BD0(m, p, angle);
    func_116B28(dst, m, src);
}
