/* RAC5 role
 * Symbol: func_0F95F0
 * Name: FindSphereContactWithObject
 * Kind: descriptive
 * Subsystem: Collision / Sphere test
 * Confidence: high
 * Behavior: Tests a sphere against another object. Builds the center and
 *   half extents of the object's box, transforms the center and runs the
 *   oriented-box test; returns 0 when that fails. Otherwise returns the result
 *   of the triangle test and lets it write the contact radius, position and
 *   normal to the first three arguments.
 * Evidence: func_0E18B0 tests a point within a distance of an oriented box,
 *   and func_0D7930 finds a sphere contact against transformed triangles and
 *   writes those three outputs. The object pointer lies inside a larger record
 *   whose matrix starts 0x50 bytes earlier.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F95F0, LEVEL_21.REL + 0x0F95F0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F95F0 */
typedef struct {
    char pad_00[0x34];
    float min[3];
    float max[3];
} Box;

typedef struct {
    float ax[3];
    float ay[3];
    float az[3];
    char pad_24[0x4C - 0x24];
    Box *box;
} Frame;

extern void func_0EABF0(float *a0, float *a1, float *a2);
extern int func_0E18B0(float r, float *p, float *c, float *e, float *ax, float *ay, float *az, float s);
extern unsigned char func_0D7930(float *radius_out, float *position_out, float *normal_out, float *surface_out,
                                 float *center, float radius, Box *box, float *m, unsigned int excluded);

static __inline__ void Mid3(float *d, float *a, float *b)
{
    float x = (a[0] + b[0]) * 0.5f;
    float y = (a[1] + b[1]) * 0.5f;
    float z = (a[2] + b[2]) * 0.5f;

    d[0] = x;
    d[1] = y;
    d[2] = z;
}

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ float Len2(float *v)
{
    float y = v[1] * v[1];

    return v[0] * v[0] + y + v[2] * v[2];
}

static __inline__ unsigned char Overlap(float *w, float *pos, float *nrm, char *p, float *pt, float radius, float *c, float *h, float *t)
{
    float *v = (float *)(p - 0x38);
    Frame *m = (Frame *)(p - 0x50);
    Box *box = m->box;
    float r2 = radius * radius;
    float d2 = Len2(v);

    Mid3(c, box->min, box->max);
    Sub3(h, c, box->min);
    func_0EABF0(t, m->ax, c);
    if (!(unsigned char)func_0E18B0(r2, pt, t, h, m->ax, m->ay, v, d2)) {
        return 0;
    }
    return func_0D7930(w, pos, nrm, c, pt, radius, box, m->ax, 0);
}

unsigned char func_0F95F0(float *radius_out, float *position_out, float *normal_out, char *p, float *pt, float radius)
{
    float c[4];
    float h[4];
    float t[4];

    return Overlap(radius_out, position_out, normal_out, p, pt, radius, c, h, t);
}
