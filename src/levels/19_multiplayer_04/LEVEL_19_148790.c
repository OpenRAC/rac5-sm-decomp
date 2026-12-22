/* RAC5 role
 * Symbol: func_148790
 * Name: EmitDamageParticles
 * Kind: inferred
 * Subsystem: Effects / Emission
 * Confidence: medium
 * Behavior: Advances two emission counters of an object. The rate grows from
 *   0 to 1 as the state value at offset 0x24 falls from 200 to 0; one counter
 *   grows by 2 and the other by 5 times the rate. The whole part of a counter
 *   that reached 1 is taken off and used as a particle count: the first group
 *   starts at one offset in object space, the second at one of two offsets
 *   chosen at random, with a copy of the object matrix and a speed from a
 *   table.
 * Evidence: func_104C00 is VEC_MulMat4Vec3 and transforms the offset by the
 *   object matrix; func_0E8B80 and func_0D1238 receive a particle system, a
 *   record, the count and two zero floats. The class of the object and the
 *   meaning of the value 200 are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x148790; one complete USA placement
 */

/* LEVEL_19.REL:0x148790 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x24];
    float health;
    float debris;
    float smoke;
} Rec;

typedef struct {
    Matrix mat;
    char pad40[0x18];
    Rec *rec;
} Obj;

typedef struct {
    Vec3 pos;
    float radius;
    float a;
    float b;
    float c;
    int d;
    const void *shape;
} SmokeDesc;

typedef struct {
    Matrix *m;
    float speed;
    float spread;
    const void *shape;
} DebrisDesc;

typedef struct {
    void *system;
    int index;
} DebrisRef;

extern float floorf(float);
extern int rand(void);
extern void func_104C00(Vec3 *dst, const Matrix *mat, const Vec3 *v);
extern void func_0E8B80(void *system, SmokeDesc *desc, int count, float f1, float f2);
extern void func_0D1238(DebrisRef *ref, DebrisDesc *desc, int count, float f1, float f2);

extern const char D_001D46A0[];
extern const Vec3 D_001D46C8;
extern const Vec3 D_001D46D8[];
extern const float D_001D46F0[];
extern char D_002E5228[];
extern void *D_002E5268;
extern void *D_002E526C;

static inline int RandMod(int n)
{
    return rand() % n;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->m[8] = s->m[8];
    d->m[9] = s->m[9];
    d->m[10] = s->m[10];
    d->m[11] = s->m[11];
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[12] = s->m[12];
    d->m[13] = s->m[13];
    d->m[14] = s->m[14];
    d->m[15] = s->m[15];
}

static inline void StartSmoke(SmokeDesc *desc, int count, float f1, float f2)
{
    desc->shape = D_001D46A0;
    desc->a = 0.3f;
    desc->b = -1.0f;
    desc->d = 0;
    desc->c = 1.0f;
    func_0E8B80(D_002E526C, desc, count, f1, f2);
}

static inline void EmitSmoke(const Matrix *mat, float n)
{
    SmokeDesc desc;

    func_104C00(&desc.pos, mat, &D_001D46C8);
    desc.radius = 0.0f;
    StartSmoke(&desc, n, desc.radius, desc.radius);
}

static inline void StartDebris(DebrisDesc *desc, int count, float f1, float f2)
{
    DebrisRef ref;

    ref.system = D_002E5268;
    ref.index = 0;
    func_0D1238(&ref, desc, count, f1, f2);
}

void func_148790(Obj *obj)
{
    Rec *rec = obj->rec;
    float t;
    float n;

    if (rec->health != 200.0f) {
        t = 1.0f - rec->health / 200.0f;
        rec->smoke += t * 2.0f;
        rec->debris += t * 5.0f;
        if (rec->smoke >= 1.0f) {
            n = floorf(rec->smoke);
            rec->smoke -= n;
            EmitSmoke(&obj->mat, n);
        }
        if (rec->debris >= 1.0f) {
            DebrisDesc desc;
            Matrix m;
            unsigned char i;

            n = floorf(rec->debris);
            rec->debris -= n;
            i = RandMod(2);
            CopyMatrix(&m, &obj->mat);
            desc.speed = D_001D46F0[i];
            func_104C00((Vec3 *)&m.m[12], &obj->mat, &D_001D46D8[i]);
            desc.m = &m;
            desc.spread = 0.5f;
            desc.shape = D_002E5228;
            StartDebris(&desc, n, 0.0f, 0.0f);
        }
    }
}
