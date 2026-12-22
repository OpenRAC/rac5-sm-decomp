/* RAC5 role
 * Symbol: func_102300
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_101EC0 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_101EC0
 *   receives it with the axis. func_102DB8 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x102300; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x102300 */
extern void func_101EC0(void *a0, float *a1, float v);
extern void func_102DB8(float *out, float *m, float *src);

void func_102300(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_101EC0(m, p, angle);
    func_102DB8(dst, m, src);
}
