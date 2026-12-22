/* RAC5 role
 * Symbol: func_0FD3B8
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_0FCF78 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_0FCF78
 *   receives it with the axis. func_0FE030 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0FD3B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0FD3B8 */
extern void func_0FCF78(void *a0, float *a1, float v);
extern void func_0FE030(float *out, float *m, float *src);

void func_0FD3B8(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_0FCF78(m, p, angle);
    func_0FE030(dst, m, src);
}
