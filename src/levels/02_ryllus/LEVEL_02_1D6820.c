/* RAC5 role
 * Symbol: func_1D6820
 * Name: SpawnObjectAlongDirection
 * Kind: descriptive
 * Subsystem: Object spawning
 * Confidence: medium
 * Behavior: Builds a matrix whose third axis is the given direction, with
 *   the other two axes from cross products with the constant vector
 *   D_0022CE08, and whose position is the given point. Spawns the object of
 *   class id 0x7CC3E9BD with that matrix and, when it succeeds, passes the
 *   owner, the object and the given angle to func_1F0690. Returns the new
 *   object, or 0 when the class is not loaded or no object is available.
 * Evidence: The class is searched by the id at offset 0x24 of the 68-byte
 *   records of D_0021BD50, as accepted spawn routines do, and func_082E40
 *   creates the object from the record. The caller at 0x1B54C8 passes per-slot
 *   angles and arguments; which object the id names is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D6820; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D6820 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct {
    char pad_00[0x24];
    unsigned int id_24;
    char pad_28[0x1C];
} ClassRec;

typedef struct {
    char pad_00[0x34];
    ClassRec *recs_34;
    unsigned int count_38;
} ClassTable;

extern Vec3 D_0022CE08;
extern ClassTable *D_0021BD50;

extern float sqrtf(float x);
extern void *func_082E40(ClassRec *rec, void *arg, Mat4 *mat, int flags);
extern void *func_1F0690(void *owner, void *obj, float angle);

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.3841858e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void BasisFromDirection(Mat4 *m, Vec3 *dir)
{
    m->dir.x = dir->x;
    m->dir.y = dir->y;
    m->dir.z = dir->z;
    Cross((Vec3 *)&m->right, &D_0022CE08, (Vec3 *)&m->dir);
    m->right.w = 0.0f;
    Normalize((Vec3 *)&m->right);
    Cross((Vec3 *)&m->up, (Vec3 *)&m->dir, (Vec3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0021BD50->count_38; i++) {
        if (D_0021BD50->recs_34[i].id_24 == id) {
            return &D_0021BD50->recs_34[i];
        }
    }
    return 0;
}

static __inline__ void *Spawn(unsigned int id, void *arg, Mat4 *m, int flags)
{
    ClassRec *rec = FindClass(id);

    if (rec == 0) {
        return 0;
    }
    return func_082E40(rec, arg, m, flags);
}

void *func_1D6820(void *owner, void *arg, Vec3 *pos, Vec3 *dir, float angle)
{
    Mat4 m;
    void *obj;

    BasisFromDirection(&m, dir);
    m.pos.w = 1.0f;
    m.pos.x = pos->x;
    m.pos.y = pos->y;
    m.pos.z = pos->z;
    m.right.w = 0.0f;
    m.up.w = 0.0f;
    m.dir.w = 0.0f;
    obj = Spawn(0x7CC3E9BD, arg, &m, 0xFF);
    if (obj != 0) {
        func_1F0690(owner, obj, angle);
    }
    return obj;
}
