/* RAC5 role
 * Symbol: func_122548
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_122108 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_122108
 *   receives it with the axis. func_124060 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x122548; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x122548 */
extern void func_122108(void *a0, float *a1, float v);
extern void func_124060(float *out, float *m, float *src);

void func_122548(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_122108(m, p, angle);
    func_124060(dst, m, src);
}
