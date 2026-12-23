/* RAC5 role
 * Symbol: func_194A30
 * Name: EmitDebrisSpray
 * Kind: descriptive
 * Subsystem: Effects / Impact
 * Confidence: medium
 * Behavior: Runs the impact effect named by the source record when it has
 *   one. If the flag is set, about half of the time it also builds a basis
 *   around the given direction, draws three components from a random sequence
 *   (side -1 to 1, a small vertical offset, forward 0.3 to 1), normalizes the
 *   combined direction and adds a record with the position and that direction.
 *   The length of the beam that the callers pass is not read.
 * Evidence: func_0F6328 indexes an effect table, func_12D3D8 builds two axes
 *   from the direction and func_1E8948 appends the record to the object at
 *   D_003AEB20. The kind of particle is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x194A30; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x194A30 */
typedef struct { float x, y, z; } V3;
typedef struct {
    char pad0[0x74];
    V3 v74;
    V3 v80;
} Obj;
typedef struct {
    char pad0[0xD8];
    int w_d8;
} Src;
typedef struct { V3 r, u, f; } Basis;
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern void func_0F6328(unsigned int index, void *v);
extern void func_12D3D8(V3 *a, V3 *b, V3 *c, V3 *d, V3 *e);
extern void func_1E8948(char *owner, const void *position, const void *direction);
extern char D_003AEB20[];

static __inline__ float Step(float x)
{
    int q;
    float f;

    q = (int)(x * 7.8263793e-06f);
    f = (float)q;
    return fabsf((x - f * 127773.0f) * 16807.0f - f * 2836.0f);
}

static __inline__ void Copy(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set(V3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void MakeBasis(Basis *m, V3 *dir, V3 *up, V3 *alt)
{
    func_12D3D8(&m->r, &m->u, dir, up, alt);
    Copy(&m->f, dir);
}

static __inline__ float Range(float *seed, float k, float lo)
{
    *seed = Step(*seed);
    return *seed * k + lo;
}

void func_194A30(Obj *obj, float length, void *arg, V3 *dir, Src *src, int flag)
{
    Basis basis;
    V3 out;
    float seed, r1, r2, r3, len, inv;

    if (src->w_d8 != -1) {
        func_0F6328(src->w_d8, arg);
    }
    if (flag != 0) {
        seed = (float)rand();
        if (seed * 4.656613e-10f < 0.5f) {
            MakeBasis(&basis, dir, &obj->v80, &obj->v74);
            r1 = Range(&seed, 9.3132257e-10f, -1.0f);
            r2 = Range(&seed, 4.6566129e-11f, -0.05f);
            r3 = Range(&seed, 3.2596290e-10f, 0.3f);
            len = sqrtf(r1 * r1 + r2 * r2 + r3 * r3);
            inv = 1.0f / len;
            Set(&out, (r1 * basis.r.x + r2 * basis.u.x + r3 * basis.f.x) * inv,
                (r1 * basis.r.y + r2 * basis.u.y + r3 * basis.f.y) * inv,
                (r1 * basis.r.z + r2 * basis.u.z + r3 * basis.f.z) * inv);
            func_1E8948(D_003AEB20, arg, &out);
        }
    }
}
