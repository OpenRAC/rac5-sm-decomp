/* RAC5 role
 * Symbol: func_103048
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_102C98 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_102C98
 *   receives it with the axis. func_103B00 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x103048; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x103048 */
extern void func_102C98(void *a0, float *a1, float v);
extern void func_103B00(float *out, float *m, float *src);

void func_103048(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_102C98(m, p, angle);
    func_103B00(dst, m, src);
}
