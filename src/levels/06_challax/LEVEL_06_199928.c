/* RAC5 role
 * Symbol: func_199928
 * Name: FireBothMuzzles
 * Kind: inferred
 * Subsystem: Objects / Weapons
 * Confidence: medium
 * Behavior: Builds an orientation that keeps the horizontal heading of the
 *   object and tilts it to the height of the focus point, then creates one
 *   shot from each of two muzzle offsets with that orientation.
 * Evidence: func_018B30 copies the global focus position, func_11C388
 *   transforms the offsets D_002141A0 and D_002141B0 into world positions and
 *   func_19A068 creates a pooled object from the matrix, the owner and a value
 *   of the owner record. The original name and the class of the object are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x199928; one complete USA placement
 */

/* LEVEL_06.REL:0x199928 */
typedef struct Obj {
    char pad0[0x20]; float dx; char pad24[4]; float dz; char pad2c[4];
    float pos[3]; char pad3c[0x18]; int **p54;
} Obj;
typedef struct Mtx {
    float x[4];
    float y[4];
    float z[4];
    float w[4];
} Mtx;
extern float D_00206D08[];
extern char D_002141A0[];
extern char D_002141B0[];
extern float sqrtf(float);
extern void func_018B30(float *v);
extern void func_11C388(float *out, Obj *o, char *offset);
extern void *func_19A068(Mtx *m, Obj *o, int a);

static inline void Norm3(float *v)
{
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(l < 2.3841858e-7f)) {
        float r = 1.0f / sqrtf(l);
        v[0] *= r;
        v[1] *= r;
        v[2] *= r;
    }
}

static inline void Cross(float *o, float *p, float *q)
{
    o[0] = p[1] * q[2] - p[2] * q[1];
    o[1] = p[2] * q[0] - p[0] * q[2];
    o[2] = p[0] * q[1] - p[1] * q[0];
}

static inline void SetAffine(Mtx *m)
{
    m->x[3] = 0.0f;
    m->y[3] = 0.0f;
    m->z[3] = 0.0f;
    m->w[3] = 1.0f;
}

void func_199928(Obj *o)
{
    float target[4];
    float dir[4];
    Mtx m;
    int **slot = o->p54;
    float len;

    func_018B30(target);
    dir[0] = target[0] - o->pos[0];
    dir[2] = target[2] - o->pos[2];
    len = sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
    dir[0] = len * o->dx;
    dir[1] = target[1] - o->pos[1];
    dir[2] = len * o->dz;
    Norm3(dir);
    m.z[0] = dir[0];
    m.z[1] = 0.0f;
    m.z[2] = dir[2];
    Cross(m.x, D_00206D08, m.z);
    m.x[3] = 0.0f;
    Norm3(m.x);
    Cross(m.y, m.z, m.x);
    SetAffine(&m);
    func_11C388(m.w, o, D_002141A0);
    func_19A068(&m, o, (int)*slot);
    func_11C388(m.w, o, D_002141B0);
    func_19A068(&m, o, (int)*slot);
}
