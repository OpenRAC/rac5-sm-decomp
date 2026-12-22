/* RAC5 role
 * Symbol: func_12A4A0
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_12A0F0 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_12A0F0
 *   receives it with the axis. func_12C1D8 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x12A4A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x12A4A0 */
extern void func_12A0F0(void *a0, float *a1, float v);
extern void func_12C1D8(float *out, float *m, float *src);

void func_12A4A0(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_12A0F0(m, p, angle);
    func_12C1D8(dst, m, src);
}
