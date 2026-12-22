/* RAC5 role
 * Symbol: func_033708
 * Name: StoreOffsetTriangle
 * Kind: descriptive
 * Subsystem: Vector math / Transformed points
 * Confidence: high
 * Behavior: Copies the origin to the selected record, then writes three
 *   points obtained by moving the origin along the three axes of a matrix by
 *   table offsets.
 * Evidence: D_002274A0 holds three offset triples. The points are stored 12
 *   bytes apart in the 36-byte group of the selected index. The surface that
 *   uses the points is not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x033708; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x033708 */
extern void func_162F10(void *a0, float *a1);
extern float D_002274A0[3][3];

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void AddScaled(float *dst, float *src, float s)
{
    dst[0] += src[0] * s;
    dst[1] += src[1] * s;
    dst[2] += src[2] * s;
}

void func_033708(char *obj, float *v, float *m, int n)
{
    char *base;
    unsigned int i;
    float *d;
    float tmp[3];
    int off;

    base = *(char **)(obj + 0x58);
    off = n * 4;
    func_162F10(*(void **)(base + off + 4), v);
    for (i = 0; i < 3; i++) {
        d = D_002274A0[i];
        tmp[0] = v[0];
        tmp[1] = v[1];
        tmp[2] = v[2];
        AddScaled(tmp, m, d[0]);
        AddScaled(tmp, m + 4, d[1]);
        AddScaled(tmp, m + 8, d[2]);
        Copy3((float *)(base + (n * 3 + i) * 12 + 12), tmp);
    }
}
