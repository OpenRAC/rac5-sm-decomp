/* RAC5 role
 * Symbol: func_00BE00
 * Name: KeepNearestFaceHit
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Tests one face of a box with func_00BCB8 and keeps the hit when
 *   it is nearer than the best one so far. The distance, the hit point and the
 *   face normal are then stored. When the best distance is almost zero, a hit
 *   with a larger depth is refused. The sixth argument is not read.
 * Evidence: The plane offset is the dot product of the normal and the first
 *   corner. The caller tests the faces of a swept box in turn, passes the
 *   matrix as the sixth argument and reads the three outputs at the end.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x00BE00, LEVEL_02.REL + 0x00BE00,
 *   LEVEL_05.REL + 0x00BE00 and 3 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x00BE00 */
struct V3_00BE00 {
    float x;
    float y;
    float z;
};

extern int func_00BCB8(float *a0, struct V3_00BE00 *a1, void *a2, int a3, int a4, int a5,
                       float f12, float f13, float f14, float f15, float f16, float f17);

void func_00BE00(float *best, struct V3_00BE00 *hit, struct V3_00BE00 *src, float *n, struct V3_00BE00 *p, void *unused,
                 float f12, float f13, float f14, float f15, float f16)
{
    struct V3_00BE00 pos;
    char buf[0x50];
    float t[4];
    float d;

    d = p->x * n[0] + p->y * n[1] + p->z * n[2];
    if (func_00BCB8(t, &pos, buf, (int)n, 4, (int)p, -d, f12, f13, f14, f15, f16) != 0) {
        if (*best < t[0]) {
            return;
        }
        if (*best < 0.0001f && pos.z > hit->z) {
            return;
        }
        *best = t[0];
        *hit = pos;
        *src = *p;
    }
}
