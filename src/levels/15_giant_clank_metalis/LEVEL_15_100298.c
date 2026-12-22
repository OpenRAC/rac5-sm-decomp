/* RAC5 role
 * Symbol: func_100298
 * Name: TestSphereAgainstArenaMesh
 * Kind: inferred
 * Subsystem: Collision / Arena
 * Confidence: medium
 * Behavior: Takes the oriented frame stored 0x180 bytes before the given
 *   part, transforms the centre of the shared mesh box into it and tests the
 *   sphere against that oriented box with func_0E18B0. If they overlap it
 *   calls func_0D7930 with the box record, the sphere and the frame to get the
 *   contact radius, position and normal, and returns its result; otherwise it
 *   returns 0.
 * Evidence: The box record comes from the global D_002ED174 and its half
 *   extents are the difference between its centre and its minimum. Another
 *   function of this module does the same test with a different box record.
 *   That the record holds the arena mesh is inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x100298, LEVEL_21.REL + 0x100298; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x100298 */
typedef struct {
    char pad_00[0x34];
    float min[3];
    float max[3];
} Box;

typedef struct {
    float ax[3];
    float ay[3];
    float az[3];
} Frame;

extern Box *D_002ED174;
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
return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __inline__ unsigned char Overlap(float radius, float *radius_out, float *position_out, float *normal_out, char *p, float *pt, float *c, float *h, float *t)
{
    Frame *m = (Frame *)(p - 0x180);
    Box *box = D_002ED174;
    float r2 = radius * radius;
    float d2 = Len2(m->az);

    Mid3(c, box->min, box->max);
    Sub3(h, c, box->min);
    func_0EABF0(t, m->ax, c);
    if (!(unsigned char)func_0E18B0(r2, pt, t, h, m->ax, m->ay, m->az, d2)) {
        return 0;
    }
    return func_0D7930(radius_out, position_out, normal_out, c, pt, radius, box, m->ax, 0);
}

unsigned char func_100298(float radius, float *radius_out, float *position_out, float *normal_out, char *p, float *pt)
{
    float c[4];
    float h[4];
    float t[4];

    return Overlap(radius, radius_out, position_out, normal_out, p, pt, c, h, t);
}
