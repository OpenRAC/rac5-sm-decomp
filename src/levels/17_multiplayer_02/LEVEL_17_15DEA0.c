/* RAC5 role
 * Symbol: func_15DEA0
 * Name: SpawnSevenFragments
 * Kind: descriptive
 * Subsystem: Actors / Debris
 * Confidence: high
 * Behavior: Transforms seven table offsets by the source object's matrix,
 *   then for each one creates an object of a fixed class with its own variant
 *   from a table. A created object gets a copy of the source matrix, is moved
 *   by its offset, and is launched outward along the offset with a random
 *   elevation between 45 and 60 degrees. The second parameter is stored in the
 *   byte at 0x77 of every created object.
 * Evidence: func_103A68 rotates an array of vectors by a matrix, func_06FE68
 *   creates an object from the class record found by hash, and func_17B930
 *   receives the normalized direction. The meaning of the byte at 0x77 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15DEA0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15DEA0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    unsigned int key_24;
    char pad_28[0x44 - 0x28];
} Record;

typedef struct {
    char pad_00[0x34];
    Record *records_34;
    unsigned int count_38;
} Table;

typedef struct {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
} Mat4;

typedef struct {
    Mat4 mat;
    char pad_40[0x58 - 0x40];
    int w_58;
    char pad_5C[0x77 - 0x5C];
    unsigned char alpha_77;
} Obj;

extern Table *D_001A7EA0;
extern Vec3 D_001C8540[];
extern int D_001C8520[];
extern char D_001C0100[];
extern char D_001C8598[];

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern void func_103A68(Vec3 *out, Obj *src, Vec3 *tbl, int n);
extern Obj *func_06FE68(Record *rec, int id, char *cfg, int flags);
extern void func_17B930(Obj *o, int a1, char *cfg, Vec3 *dir, signed char flag);

static __inline__ float RandRange(float lo, float hi)
{
    return lo + (hi - lo) * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ Record *Find(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001A7EA0->count_38; i++) {
        if (D_001A7EA0->records_34[i].key_24 == key) {
            return &D_001A7EA0->records_34[i];
        }
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int key, int id, char *cfg)
{
    Record *rec;

    rec = Find(key);
    if (rec == 0) {
        return 0;
    }
    return func_06FE68(rec, id, cfg, 0xFF);
}

static __inline__ void CopyMat(Mat4 *d, Mat4 *s)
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

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void func_15DEA0(Obj *src, unsigned char alpha)
{
    Vec3 off[7];
    Vec3 dir;
    Obj *o;
    unsigned int i;
    float ang;
    float c;
    float len;

    func_103A68(off, src, D_001C8540, 7);
    for (i = 0; i < 7; i++) {
        o = Create(0x79BA7038u, D_001C8520[i], D_001C0100);
        if (o != 0) {
            CopyMat(&o->mat, &src->mat);
            Add3((Vec3 *)&o->mat.m30, (Vec3 *)&o->mat.m30, &off[i]);
            Copy3(&dir, &off[i]);
            ang = RandRange(0.7853981852531433f, 1.0471975803375244f);
            c = cosf(ang);
            len = dir.x * dir.x + dir.z * dir.z;
            if (!(len < 2.384185791015625e-07f)) {
                len = c / sqrtf(len);
                dir.x = len * dir.x;
                dir.z = len * dir.z;
            }
            dir.y = sinf(ang);
            func_17B930(o, o->w_58, D_001C8598, &dir, -1);
            o->alpha_77 = alpha;
        }
    }
}
