/* RAC5 role
 * Symbol: func_0E9DF0
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_0E9A40 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_0E9A40
 *   receives it with the axis. func_0EAA88 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0E9DF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0E9DF0 */
extern void func_0E9A40(void *a0, float *a1, float v);
extern void func_0EAA88(float *out, float *m, float *src);

void func_0E9DF0(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_0E9A40(m, p, angle);
    func_0EAA88(dst, m, src);
}
