/* RAC5 role
 * Symbol: func_15F220
 * Name: FireBeamPastTarget
 * Kind: descriptive
 * Subsystem: Weapons / Beam
 * Confidence: medium
 * Behavior: Fires a beam from a shooter matrix at a target position. It
 *   takes the direction from the matrix position to the target, normalizes it
 *   unless it is almost zero, and moves the end point four units past the
 *   target. The matrix is copied and shifted along two of its axes by the pair
 *   of offsets in D_00209738, a beam object is created there, and the beam is
 *   started with a life time read from the tuning table of the current level.
 *   Nothing is returned.
 * Evidence: func_160040 starts the beam effects between the object and the
 *   end point, func_078FF0 creates an object from the table entry 0x8A517B.
 *   D_00203A00 is indexed with the level number D_002043F0 minus 1 and the 0
 *   or 1 returned by func_027298, whose meaning is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x15F220; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x15F220 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    Table *table;
} Models;

typedef struct {
    float first[2][4];
    float second[2][4];
} LevelTuning;

extern Models D_001F0890;
extern float D_00209738[2];
extern int D_002043F0;
extern LevelTuning D_00203A00[];

extern float sqrtf(float x);
extern int func_027298(void);
extern void *func_078FF0(Entry *e, unsigned int variant, Mat *m, int alpha);
extern void func_160040(void *object, Vec3 *target, void *owner, float life);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Normalize(Vec3 *v)
{
    float d = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(d < 2.3841858e-07f)) {
        float len = sqrtf(d);
        float inv = 1.0f / len;

        Scale(v, inv);
    }
}

static __inline__ void MulAdd(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void CopyMat(Mat *d, Mat *s)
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

static __inline__ void Offset(Mat *t, float *offset)
{
    t->m[12] += t->m[8] * offset[1];
    t->m[14] += t->m[10] * offset[1];
    t->m[12] += t->m[0] * offset[0];
    t->m[14] += t->m[2] * offset[0];
}

static __inline__ Entry *Find(unsigned int id)
{
    unsigned int i;
    Entry *e;

    for (i = 0; i < D_001F0890.table->count; i++) {
        e = &D_001F0890.table->entries[i];
        if (e->id == id)
            return e;
    }
    return 0;
}

static __inline__ void *Spawn(unsigned int id, unsigned int variant, Mat *m, int alpha)
{
    Entry *e = Find(id);

    if (e == 0)
        return 0;
    return func_078FF0(e, variant, m, alpha);
}

static __inline__ float CurrentTuning(int slot)
{
    return D_00203A00[D_002043F0 - 1].second[func_027298()][slot];
}

void func_15F220(Mat *m, Vec3 *target, void *owner)
{
    Vec3 p;
    Mat t;
    void *object;

    Sub(&p, target, (Vec3 *)&m->m[12]);
    Normalize(&p);
    MulAdd(&p, target, &p, 4.0f);
    CopyMat(&t, m);
    Offset(&t, D_00209738);
    object = Spawn(0x8A517B, 0, &t, 0xFF);
    func_160040(object, &p, owner, CurrentTuning(2));
}
