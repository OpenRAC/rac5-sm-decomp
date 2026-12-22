/* RAC5 role
 * Symbol: func_127588
 * Name: RotateVectorAroundAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds a rotation matrix from an axis and an angle with
 *   func_127148 and writes the source vector transformed by it to the
 *   destination. Returns nothing.
 * Evidence: The angle arrives in the first float argument and func_127148
 *   receives it with the axis. func_128E80 puts a point through a 4x4 matrix
 *   and accepts the same address for source and destination. The callers pass
 *   angles in radians.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x127588; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x127588 */
extern void func_127148(void *a0, float *a1, float v);
extern void func_128E80(float *out, float *m, float *src);

void func_127588(float *dst, float *src, float *p, float angle)
{
    float m[16];

    func_127148(m, p, angle);
    func_128E80(dst, m, src);
}
