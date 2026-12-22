/* RAC5 role
 * Symbol: func_1C43A8
 * Name: SpawnShrapnelFragments
 * Kind: descriptive
 * Subsystem: Objects / Shrapnel
 * Confidence: high
 * Behavior: Breaks an object into fragments. It starts a particle effect at
 *   a fixed offset from the object, then creates four fragments of one class,
 *   or three when the second parameter is not 0. Each fragment is placed by a
 *   named part matrix of the model and is thrown away from the effect point at
 *   a random elevation between 45 and 60 degrees.
 * Evidence: func_0EF930 starts the effect record 0x16, func_07C558 creates
 *   an object of the class found in the table of D_00206D90, func_07CEB0 reads
 *   the matrix of one model part and the accepted func_1CFC20 starts the
 *   flight of a fragment with the parameters D_00229770. The class name of the
 *   object is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C43A8; one complete USA placement
 */

/* LEVEL_01.REL:0x1C43A8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mtx {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
} Mtx;

typedef struct Class {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Class;

typedef struct ObjectPool {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ObjectPool;

typedef struct Obj {
    Mtx mat;
    char pad40[0x18];
    void *flight;
} Obj;

extern ObjectPool *D_00206D90;
extern Vec3 D_00229728;
extern int D_00229748[];
extern char D_00229770[];
extern int D_002297A0[];

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern void func_125E78(Vec3 *out, Mtx *m, Vec3 *in);
extern void func_0EF930(unsigned int kind, Vec3 *pos);
extern Obj *func_07C558(Class *cls, int id, int params, int flags);
extern float func_07CEB0(Obj *source, Obj *fragment, int part);
extern void func_125128(Mtx *out, Mtx *a, Mtx *b);
extern void func_1CFC20(Obj *o, void *flight, char *params, Vec3 *dir, char spin);

static inline float RandRange(float lo, float hi)
{
    return lo + (hi - lo) * ((float)rand() * 4.656612873077393e-10f);
}

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->count; i++) {
        if (D_00206D90->classes[i].key == key)
            return &D_00206D90->classes[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, int id)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_07C558(cls, id, 0, 0xFF);
}

static inline void CopyMtx(Mtx *d, Mtx *s)
{
    d->m20 = s->m20;
    d->m21 = s->m21;
    d->m22 = s->m22;
    d->m23 = s->m23;
    d->m00 = s->m00;
    d->m01 = s->m01;
    d->m02 = s->m02;
    d->m03 = s->m03;
    d->m10 = s->m10;
    d->m11 = s->m11;
    d->m12 = s->m12;
    d->m13 = s->m13;
    d->m30 = s->m30;
    d->m31 = s->m31;
    d->m32 = s->m32;
    d->m33 = s->m33;
}

static inline void SetLength2D(Vec3 *v, float length)
{
    float len = v->x * v->x + v->z * v->z;

    if (!(len < 2.3841858e-7f)) {
        len = length / sqrtf(len);
        v->x = len * v->x;
        v->z = len * v->z;
    }
}

void func_1C43A8(Obj *source, int skipFirst)
{
    Mtx m;
    Vec3 dir;
    Obj *fragment;
    unsigned int i;
    float angle;

    CopyMtx(&m, &source->mat);
    func_125E78((Vec3 *)&m.m30, &source->mat, &D_00229728);
    m.m33 = 1.0f;
    func_0EF930(0x16, (Vec3 *)&m.m30);
    for (i = skipFirst != 0; i < 4; i++) {
        fragment = Create(0x1B1C48CE, D_00229748[i]);
        if (fragment != 0) {
            func_07CEB0(source, fragment, D_002297A0[i]);
            func_125128(&fragment->mat, &fragment->mat, &source->mat);
            dir.x = fragment->mat.m30 - m.m30;
            dir.z = fragment->mat.m32 - m.m32;
            angle = RandRange(0.7853981852531433f, 1.0471975803375244f);
            SetLength2D(&dir, cosf(angle));
            dir.y = sinf(angle);
            func_1CFC20(fragment, fragment->flight, D_00229770, &dir, -1);
        }
    }
}
