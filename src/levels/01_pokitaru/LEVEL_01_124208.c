/* RAC5 role
 * Symbol: func_124208
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_123DC8 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_123DC8
 *   receives it with the axis. func_125E78 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x124208; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x124208 */
extern void func_123DC8(void *a0, float *a1, float v);
extern void func_125E78(float *out, float *m, float *src);

void func_124208(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_123DC8(m, p, angle);
    func_125E78(dst, m, src);
}
