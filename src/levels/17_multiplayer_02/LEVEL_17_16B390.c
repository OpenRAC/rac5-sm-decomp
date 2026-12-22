/* RAC5 role
 * Symbol: func_16B390
 * Name: SpawnDebrisPiece
 * Kind: inferred
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Creates one debris object of a given kind from a source object.
 *   The new object gets the source matrix, moved by an offset per kind and
 *   turned by an angle per kind. The offset direction is then given a random
 *   elevation between 45 and 60 degrees: its horizontal length becomes the
 *   cosine and its height the sine. The kind is stored in the object's
 *   particle record, which func_17B930 starts with that direction, and the
 *   last argument is kept at offset 0x77. Nothing happens when the object
 *   cannot be created.
 * Evidence: func_1039C8 is VEC_MulMat4Vec3ZeroW and func_103708 is
 *   VEC_MultiplyMatrix4By3; func_17B930 takes a settings record and a
 *   direction. D_001C97E0, D_001C9930 and D_001C99C0 are tables indexed by the
 *   kind. What throws the debris and the use of the last argument are not
 *   known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16B390; one complete USA placement
 */

/* LEVEL_17.REL:0x16B390 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float m[12];
} Matrix3;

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
typedef struct Template Template;

extern Registry *D_001A7EA0;
extern const unsigned int D_001C97E0[];
extern Template D_001C0100;
extern const Vec3 D_001C9930[];
extern const float D_001C99C0[];
extern Settings D_001C99F0;

extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern int rand(void);
extern Obj *func_06FE68(Entry *entry, unsigned int id, Template *parent, int slot);
extern void func_1039C8(Vec3 *out, const Matrix *m, const Vec3 *v);
extern void func_102F00(Matrix3 *m, float angle);
extern void func_103708(Matrix *out, const Matrix *a, const Matrix3 *b);
extern void func_17B930(Obj *obj, Particle *particle, Settings *settings, Vec3 *direction, signed char frame);

static inline Entry *FindEntry(unsigned int id)
{
    Registry *registry = D_001A7EA0;
    unsigned int i;

    for (i = 0; i < registry->count; i++) {
        if (registry->entries[i].id == id)
            return &registry->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, unsigned int id, Template *parent)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_06FE68(entry, id, parent, 0xFF);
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

static inline void Add(Vec3 *d, const Vec3 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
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

void func_16B390(Obj *source, unsigned char kind, unsigned char owner)
{
    Obj *obj;
    Particle *particle;
    Vec3 dir;
    Matrix3 turn;
    float angle;

    obj = Create(0x10A4911C, D_001C97E0[kind], &D_001C0100);
    if (obj == 0)
        return;
    func_1039C8(&dir, &source->mat, &D_001C9930[kind]);
    CopyMatrix(&obj->mat, &source->mat);
    Add((Vec3 *)&obj->mat.m[12], &dir);
    func_102F00(&turn, D_001C99C0[kind]);
    func_103708(&obj->mat, &obj->mat, &turn);
    angle = RandomRange(0.7853982f, 0.2617994f);
    SetLength2D(&dir, cosf(angle));
    dir.y = sinf(angle);
    particle = obj->particle;
    particle->kind = kind;
    func_17B930(obj, particle, &D_001C99F0, &dir, -1);
    obj->owner = owner;
}
