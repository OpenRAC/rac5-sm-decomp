/* RAC5 role
 * Symbol: func_11A118
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_119CD8 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_119CD8
 *   receives it with the axis. func_11BA10 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x11A118; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x11A118 */
extern void func_119CD8(void *a0, float *a1, float v);
extern void func_11BA10(float *out, float *m, float *src);

void func_11A118(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_119CD8(m, p, angle);
    func_11BA10(dst, m, src);
}
