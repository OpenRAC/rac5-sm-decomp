/* RAC5 role
 * Symbol: func_1D4490
 * Name: FireShotBetweenPoints
 * Kind: descriptive
 * Subsystem: Enemies / Shot
 * Confidence: high
 * Behavior: Fires a shot from one point toward another. It builds a matrix
 *   that looks from the first point to the second, creates the shot object
 *   with it, starts it at speed 10 with the owner and the damage value of the
 *   owner, and adds a flash effect at the first point.
 * Evidence: func_07C350 creates an object from the library entry with key
 *   0x702BF650, func_1D5C10 stores the speed, owner and damage and measures
 *   the range with a ray, and func_0DBF08 draws the flash. An accepted
 *   function calls it for two points of its object. The enemy is not
 *   identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D4490, LEVEL_03.REL + 0x1EEB18; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_03.REL:0x1D4490 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Library;

typedef struct {
    char pad00[0x2C];
    int damage;
} Info;

typedef struct Object {
    char pad00[0x54];
    Info *info;
} Object;

extern Vec3 D_00230D88;
extern Library *D_0021F410;
extern float sqrtf(float x);
extern Object *func_07C350(Entry *entry, unsigned int key, Vec4 *matrix, int flags);
extern void func_1D5C10(float speed, Object *shot, int owner, int damage);
extern void func_0DBF08(float scale, float amount, float time, int kind, const Vec3 *position, unsigned int color, int mode, int index, int mask, unsigned int flags);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec4 *v)
{
    float length = Dot(v, v);

    if (!(length < 2.384185791015625e-07f)) {
        float inverse = 1.0f / Sqrt(length);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetPosition(Vec4 *m, const Vec3 *p)
{
    m[3].x = p->x;
    m[3].y = p->y;
    m[3].z = p->z;
    m[3].w = 1.0f;
}

static __inline__ void SetSideAndUp(Vec4 *m)
{
    Cross(&m[0], (const Vec4 *)&D_00230D88, &m[2]);
    m[0].w = 0.0f;
    Normalize(&m[0]);
    Cross(&m[1], &m[2], &m[0]);
    m[1].w = 0.0f;
}

static __inline__ void ClearW(Vec4 *m)
{
    m[0].w = 0.0f;
    m[1].w = 0.0f;
    m[2].w = 0.0f;
}

static __inline__ Entry *FindEntry(Library *library, unsigned int key)
{
    Entry *entry;
    unsigned int i;

    for (i = 0; i < library->count; i++) {
        entry = &library->entries[i];
        if (entry->key == key) {
            return entry;
        }
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int key, Vec4 *matrix)
{
    Entry *entry = FindEntry(D_0021F410, key);

    if (entry == 0) {
        return 0;
    }
    return func_07C350(entry, 0, matrix, 0xFF);
}

void func_1D4490(Object *object, const Vec3 *from, const Vec3 *to)
{
    Info *info = object->info;
    Vec4 m[4];
    Object *shot;

    Subtract(&m[2], to, from);
    Normalize(&m[2]);
    m[2].w = 0.0f;
    SetSideAndUp(m);
    SetPosition(m, from);
    ClearW(m);
    shot = Spawn(0x702BF650, m);
    if (shot != 0) {
        func_1D5C10(10.0f, shot, (int)object, info->damage);
        func_0DBF08(2.0f, 0.0f, 0.083333336f, 0, from, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF);
    }
}
