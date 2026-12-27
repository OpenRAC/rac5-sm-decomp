/* RAC5 role
 * Symbol: func_035B08
 * Name: DampAttachmentRotation
 * Kind: descriptive
 * Subsystem: Physics / Springs
 * Confidence: high
 * Behavior: Cycles the three transform axes and smooths the angle toward minus a
 *   quarter turn times the requested rate. Applies the resulting rotation.
 * Evidence: DrawElectroTorso and UpdateVehicleEffects share this step. The angle and
 *   velocity updates use 0.48 and damping near 0.67032.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x035C18
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 r0;
    float p0;
    Vec3 r1;
    float p1;
    Vec3 r2;
    float p2;
    char pad30[0x40];
    float angle;
} Mat;

static __inline__ void CopyVec3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

typedef struct {
    char pad00[4];
    float rate;
} Ctx;

extern float func_084F28(int a0, int a1, int a2);
extern void func_135350(float *out, float angle);
extern void func_1360F0(Mat *dst, float *a, Mat *b);

void func_035B08(Ctx *c, int a1, Mat *m, float *vel, int a4)
{
    Vec3 tmp;
    float rot[12];
    float a;
    float b;
    float s;
    float t;

    func_084F28(a1, (int)m, a4);
    CopyVec3(&tmp, &m->r2);
    CopyVec3(&m->r2, &m->r0);
    CopyVec3(&m->r0, &m->r1);
    CopyVec3(&m->r1, &tmp);
    s = c->rate * -1.5707963705062866f;
    a = m->angle - s;
    b = (vel[0] + a * 0.48f) * 0.6703200340270996f;
    t = b + a * 0.6703200340270996f;
    vel[0] = b - t * 0.48f;
    m->angle = t + s;
    func_135350(rot, t + s);
    func_1360F0(m, rot, m);
}
