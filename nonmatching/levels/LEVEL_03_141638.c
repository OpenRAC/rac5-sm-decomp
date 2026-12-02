/* USA LEVEL_03.REL:141638. Builds a frame for an active slot and updates its associated settings.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:141638: 908/992 linked bytes,
 * 246 differing words, first difference +0x4.
 * LEVEL_23.REL:1370E0: 908/992 linked bytes,
 * 246 differing words, first difference +0x4.
 * Reopen when the following can be tested. Reproduce the float-by-float
 * frame copy and verify the slot pointer and height readers at both
 * placements.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    Vec4 x, y, z, p;
} Matrix;

typedef struct {
    char pad[4];
    Matrix m;
} InputFrame;

extern Matrix D_0024FFC0;
extern Matrix *D_0025055C;
extern float D_0025029C, D_002502A0;
extern void func_03A0C0(void *obj);
extern void func_003720(int a, int b, float x, float y);
extern void func_0039D0(int a, float value, int b);
extern void func_003A00(int a, float value, int b);
extern void func_003A28(int a, int b, float value);
extern void func_003198(float rate, Vec3 *pos, int snap);
extern void func_0033A8(void *sample);
extern void func_0038F0(float *vec, void *arg, void *mode, float value);
extern float sqrtf(float);

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    if (2.384185791015625e-7f <= s) {
        float r = 1.0f / sqrtf(s);
        v->x *= r;
        v->y *= r;
        v->z *= r;
    }
}

int func_141638(const void *enabled, const InputFrame *input)
{
    Matrix *out;
    Matrix *m = &D_0024FFC0;

    if (!enabled || !input || !D_0025055C)
        return 0;
    func_03A0C0(m);
    out = D_0025055C;
    m->z = input->m.z;
    m->p = input->m.p;
    Normalize(&m->z.v);

    m->x.v.x = input->m.y.v.y * m->z.v.z - input->m.y.v.z * m->z.v.y;
    m->x.v.y = input->m.y.v.z * m->z.v.x - input->m.y.v.x * m->z.v.z;
    m->x.w = 0.0f;
    m->x.v.z = input->m.y.v.x * m->z.v.y - input->m.y.v.y * m->z.v.x;
    Normalize(&m->x.v);

    m->y.v.x = m->z.v.y * m->x.v.z - m->z.v.z * m->x.v.y;
    m->y.v.y = m->z.v.z * m->x.v.x - m->z.v.x * m->x.v.z;
    m->y.v.z = m->z.v.x * m->x.v.y - m->z.v.y * m->x.v.x;
    m->y.w = 0.0f;
    D_0025029C = m->p.v.y;
    D_002502A0 = m->p.v.y;

    out->z = m->z;
    out->x = m->x;
    out->y = m->y;
    out->p = m->p;
    func_003720(99, 3, 6.0f, 1.0f);
    func_0039D0(0, 1.0f, 3);
    func_003A00(0, 1.0f, 3);
    func_003A28(0, 3, 1.0f);
    func_003198(0.0f, &m->p.v, 1);
    func_0033A8(&m->z);
    func_0038F0(&m->z.v.x, 0, (void *)3, 1.0f);
    return 1;
}
