/* RAC5 role
 * Symbol: func_11D648
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_11D208 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_11D208
 *   receives it with the axis. func_11EF40 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x11D648; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x11D648 */
extern void func_11D208(void *a0, float *a1, float v);
extern void func_11EF40(float *out, float *m, float *src);

void func_11D648(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_11D208(m, p, angle);
    func_11EF40(dst, m, src);
}
