/* RAC5 role
 * Symbol: func_11A870
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_11A430 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_11A430
 *   receives it with the axis. func_11C388 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x11A870; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x11A870 */
extern void func_11A430(void *a0, float *a1, float v);
extern void func_11C388(float *out, float *m, float *src);

void func_11A870(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_11A430(m, p, angle);
    func_11C388(dst, m, src);
}
