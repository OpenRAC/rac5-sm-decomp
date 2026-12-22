/* RAC5 role
 * Symbol: func_1B71F0
 * Name: PlaceMirroredAttachments
 * Kind: descriptive
 * Subsystem: Object transform / Attachments
 * Confidence: high
 * Behavior: Places up to four attached objects around a source transform.
 *   Each position is offset along the source's first and third axes by table
 *   values, and the orientation is mirrored on alternating objects.
 * Evidence: D_0023C820 holds two offsets per object. The height comes from
 *   the first transform and the ground position from the second. Objects 0 and
 *   2 negate one axis, and objects 1 and 3 negate the other.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B71F0; one complete USA placement
 */

/* LEVEL_07.REL:0x1B71F0 */
extern float D_0023C820[][2];

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Neg3(float *dst, float *src)
{
    dst[0] = -src[0];
    dst[1] = -src[1];
    dst[2] = -src[2];
}

static __inline__ void MulAddXZ(float *dst, float *base, float *dir, float s)
{
    dst[0] = base[0] + dir[0] * s;
    dst[2] = base[2] + dir[2] * s;
}

static __inline__ void AddMulXZ(float *dst, float *dir, float s)
{
    dst[0] += dir[0] * s;
    dst[2] += dir[2] * s;
}

void func_1B71F0(float *a, float *b)
{
    float **list;
    float *p;
    float *d;
    unsigned int i;

    list = *(float ***)(a + 21);
    for (i = 0; i < 4; i++) {
        p = list[i];
        d = D_0023C820[i];
        if (p != 0) {
            p[13] = a[13];
            MulAddXZ(p + 12, b + 12, a + 8, d[1]);
            AddMulXZ(p + 12, a, d[0]);
            if (i == 0 || i == 2) {
                Copy3(p + 8, b + 4);
                Neg3(p, b);
            } else {
                Neg3(p + 8, b + 4);
                Copy3(p, b);
            }
            Copy3(p + 4, b + 8);
        }
    }
}
