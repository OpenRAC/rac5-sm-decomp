/* RAC5 role
 * Symbol: func_0DBF70
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_0DBD18 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_0DBD18
 *   receives it with the axis. func_0DC938 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0DBF70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0DBF70 */
extern void func_0DBD18(void *a0, float *a1, float v);
extern void func_0DC938(float *out, float *m, float *src);

void func_0DBF70(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_0DBD18(m, p, angle);
    func_0DC938(dst, m, src);
}
