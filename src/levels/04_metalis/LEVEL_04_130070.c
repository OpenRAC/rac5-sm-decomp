/* RAC5 role
 * Symbol: func_130070
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_12FC30 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_12FC30
 *   receives it with the axis. func_132058 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x130070; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x130070 */
extern void func_12FC30(void *a0, float *a1, float v);
extern void func_132058(float *out, float *m, float *src);

void func_130070(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_12FC30(m, p, angle);
    func_132058(dst, m, src);
}
