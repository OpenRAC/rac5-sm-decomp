/* RAC5 role
 * Symbol: func_135498
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_135058 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_135058
 *   receives it with the axis. func_137108 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x135498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x135498 */
extern void func_135058(void *a0, float *a1, float v);
extern void func_137108(float *out, float *m, float *src);

void func_135498(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_135058(m, p, angle);
    func_137108(dst, m, src);
}
