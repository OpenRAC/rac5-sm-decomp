/* RAC5 role
 * Symbol: func_165190
 * Name: SpawnObjectPieces
 * Kind: inferred
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Breaks an object into four flying pieces. A center point is the
 *   offset D_00237A88 transformed by the object's matrix. For each entry of
 *   two tables it creates an object of class 0xBBF1A172, places it with the
 *   matrix of one bone combined with the source matrix, and launches it away
 *   from the center: the planar direction is given the cosine and the height
 *   the sine of a random angle between 45 and 60 degrees. The last argument is
 *   stored in every piece at offset 0x77. A piece that cannot be created is
 *   skipped.
 * Evidence: func_080310 fills the matrix of a bone, func_1310E8 is
 *   VEC_MultiplyMatrix4 and func_1E6140 starts the particle record with
 *   settings and a direction, as in the single-piece function
 *   LEVEL_17:0x16B390. The class of the source object is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x165190; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x165190 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    char pad00[0x24];
    unsigned char kind;
} Particle;

typedef struct {
    Matrix mat;
    char pad40[0x18];
    Particle *particle;
    char pad5C[0x1B];
    unsigned char owner;
} Obj;

typedef struct Settings Settings;

extern Registry *D_002201B0;
extern const Vec3 D_00237A88;
extern const unsigned int D_00237A98[4];
extern const int D_00237AD8[4];
extern Settings D_00237AC0;

extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern int rand(void);
extern Obj *func_07F9D0(Entry *entry, unsigned int id, Obj *parent, int slot);
extern void func_132058(Vec3 *out, const Matrix *m, const Vec3 *v);
extern float func_080310(Obj *obj, Matrix *out, int bone);
extern void func_1310E8(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_1E6140(Obj *obj, Particle *particle, Settings *settings, Vec3 *direction, signed char frame);

static inline Entry *FindEntry(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->entries[i].id == id)
            return &D_002201B0->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, unsigned int id, Obj *parent)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_07F9D0(entry, id, parent, 0xFF);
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

static inline float RandomRange(float lo, float range)
{
    return (float)rand() * 4.656613e-10f * range + lo;
}

static inline void SetLength2D(Vec3 *v, float length)
{
    float len;

    len = v->x * v->x + v->z * v->z;
    if (len < 2.3841858e-7f)
        return;
    len = length / sqrtf(len);
    v->x = len * v->x;
    v->z = len * v->z;
}

void func_165190(Obj *source, unsigned char owner)
{
    Matrix center;
    unsigned int i;

    CopyMatrix(&center, &source->mat);
    func_132058((Vec3 *)&center.m[12], &source->mat, &D_00237A88);
    center.m[15] = 1.0f;
    for (i = 0; i < 4; i++) {
        Obj *piece = Create(0xBBF1A172, D_00237A98[i], 0);

        if (piece) {
            Vec3 dir;
            float angle;

            func_080310(source, &piece->mat, D_00237AD8[i]);
            func_1310E8(&piece->mat, &piece->mat, &source->mat);
            dir.x = piece->mat.m[12] - center.m[12];
            dir.z = piece->mat.m[14] - center.m[14];
            angle = RandomRange(0.7853982f, 0.2617994f);
            SetLength2D(&dir, cosf(angle));
            dir.y = sinf(angle);
            func_1E6140(piece, piece->particle, &D_00237AC0, &dir, -1);
            piece->owner = owner;
        }
    }
}
