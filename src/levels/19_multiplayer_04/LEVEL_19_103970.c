/* RAC5 role
 * Symbol: func_103970
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_103530 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_103530
 *   receives it with the axis. func_104C00 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x103970; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x103970 */
extern void func_103530(void *a0, float *a1, float v);
extern void func_104C00(float *out, float *m, float *src);

void func_103970(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_103530(m, p, angle);
    func_104C00(dst, m, src);
}
