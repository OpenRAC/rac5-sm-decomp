/* RAC5 role
 * Symbol: func_104D78
 * Name: ApplyRotationPairs
 * Kind: descriptive
 * Subsystem: Vector math / Planar rotation
 * Confidence: medium
 * Behavior: Rotates the first pair of values by the second pair taken as
 *   cosine and sine. Then rotates the two pairs of each following group by
 *   their own cosine and sine pairs from the source rows.
 * Evidence: Every step computes x*a - y*b and x*b + y*a. Rows are 16 floats
 *   apart and their pairs start at the thirteenth value after the first six
 *   are skipped. The data that uses this layout is not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x104D78, LEVEL_02.REL + 0x10AF28,
 *   LEVEL_03.REL + 0x103610 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x104D78 */
void func_104D78(float *v, float *src, int n)
{
    float *p;
    float *end;
    float *cur;
    float *next;
    float *stop;
    float a0 = v[0];
    float a1 = v[1];
    float c = v[2];
    float s = v[3];

    v[0] = c * a0 - s * a1;
    v[1] = c * a1 + s * a0;
    p = v + 4;
    end = p + n * 4;
    src += 6;
    do {
        cur = p;
        stop = p + 4;
        next = src + 16;
        src += 12;
        do {
            float x = src[0];
            float y = src[1];
            float p0 = cur[0];
            float p1 = cur[1];
            cur[0] = x * p0 - y * p1;
            cur[1] = x * p1 + y * p0;
            cur += 2;
            src += 2;
        } while (cur != stop);
        src = next;
        p += 4;
    } while (p != end);
}
