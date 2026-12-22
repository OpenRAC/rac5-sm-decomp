/* RAC5 role
 * Symbol: func_07D5E0
 * Name: ClassifySphereInFrustum
 * Kind: descriptive
 * Subsystem: Rendering / View culling
 * Confidence: high
 * Behavior: Tests a sphere, given as center and radius, against the plane
 *   equations of the current view volume in D_0020A440. Returns 0 when the
 *   sphere is fully behind the fifth plane or any of the four planes stored
 *   with it, and 3 when it straddles the fifth plane. Otherwise returns 2 when
 *   it is fully inside, or, when it straddles one of those four planes, 1 or 3
 *   depending on the four side planes at the start of the record.
 * Evidence: Each test is the plane dot product compared with the positive
 *   and negative radius, on planes of four floats at offsets 0x00, 0x60 and
 *   0xA0 of the record. The bounding-box test of the same module uses the same
 *   record at 0x60. Which screen edge each plane stands for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x07D5E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x07D5E0 */
typedef struct Frustum {
    float side[4][4];
    char pad_40[0x20];
    float back[5][4];
} Frustum;

extern Frustum *D_0020A440;

static inline float *Elem(float (*m)[4], unsigned int row, unsigned int col)
{
    return (float *)m + col + row * 4;
}

static inline float PlaneDist(float (*p)[4], unsigned int i, float *s)
{
    return *Elem(p, i, 0) * s[0] + *Elem(p, i, 1) * s[1] + *Elem(p, i, 2) * s[2] + *Elem(p, i, 3);
}

int func_07D5E0(float *s)
{
    Frustum *g = D_0020A440;
    unsigned int i;
    int res = 2;
    float d;

    d = PlaneDist(g->back, 4, s);
    if (d < -s[3])
        return 0;
    if (-s[3] < d && d < s[3])
        return 3;
    for (i = 0; i < 4; i++) {
        d = PlaneDist(g->back, i, s);
        if (d < -s[3])
            return 0;
        if (-s[3] < d && d < s[3])
            res = 1;
    }
    if (res == 1) {
        for (i = 0; i < 4; i++) {
            d = PlaneDist(g->side, i, s);
            if (d < s[3])
                return 3;
        }
    }
    return res;
}
