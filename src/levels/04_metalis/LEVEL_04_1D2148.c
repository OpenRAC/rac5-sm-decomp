/* RAC5 role
 * Symbol: func_1D2148
 * Name: FireShotAtPoint
 * Kind: descriptive
 * Subsystem: Weapons / Enemy shot
 * Confidence: medium
 * Behavior: Takes an owner, a start point and a target point. Builds a
 *   matrix at the start point whose front axis points at the target and whose
 *   other axes come from the reference vector D_00231808, and creates an
 *   object of class record 0x702BF650 with it. When the object exists it is
 *   given its owner, the first value of the owner settings and the speed 7.5,
 *   and func_0E19E0 is called with the start point, a radius of 2 and a
 *   duration of one twelfth.
 * Evidence: func_1D3168 stores the owner and the kind in the state of the
 *   new object, scales the speed by the time step and tests the path ahead.
 *   The caller LEVEL_01:0x1BDAB0 fires twice from two points at the same
 *   target. func_0E19E0 is not described yet; its role as a shake or vibration
 *   request is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D2148; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D2148 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct Entry {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct Registry {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct Object {
    char pad00[0x54];
    int *settings;
} Object;

extern Vec4 D_00231808;
extern Registry *D_002201B0;

extern float sqrtf(float x);
extern Object *func_07F9D0(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void func_1D3168(Object *spawned, Object *owner, int kind, float scale);
extern void func_0E19E0(int player, Vec4 *position, unsigned int target, int mode, int effect, int flags, unsigned int attachment,
                        float radius, float falloff, float duration);

static inline void Sub(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void CompleteBasis(Matrix *m, Vec4 *up)
{
    Cross(&m->x, up, &m->z);
    m->x.w = 0.0f;
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
    m->y.w = 0.0f;
}

static inline void SetPosition(Matrix *m, Vec4 *position)
{
    m->w.x = position->x;
    m->w.y = position->y;
    m->w.z = position->z;
    m->w.w = 1.0f;
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->entries[i].key == key)
            return &D_002201B0->entries[i];
    }
    return 0;
}

static inline Object *Create(unsigned int id, unsigned int key, Matrix *m)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07F9D0(entry, key, m, 0xFF);
}

void func_1D2148(Object *owner, Vec4 *position, Vec4 *target)
{
    Matrix m;
    int *settings = owner->settings;
    Object *o;

    Sub(&m.z, target, position);
    Normalize(&m.z);
    m.z.w = 0.0f;
    CompleteBasis(&m, &D_00231808);
    SetPosition(&m, position);
    o = Create(0x702BF650, 0, &m);
    if (o != 0) {
        func_1D3168(o, owner, *settings, 7.5f);
        func_0E19E0(0, position, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF, 2.0f, 0.0f, 0.0833333358168602f);
    }
}
