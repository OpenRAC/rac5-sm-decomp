/* RAC5 role
 * Symbol: func_1453F8
 * Name: CreateDirectedProjectile
 * Kind: inferred
 * Subsystem: Weapons / Projectile creation
 * Confidence: medium
 * Behavior: Creates an object of class 0x0D71F6C0 at a given point. Builds
 *   its matrix from the given direction as the third axis, the up vector
 *   D_0022CB88 and two cross products, plays the sound D_003A70CC on it,
 *   starts an effect described by D_00230AA8 through func_0E9A28, stores the
 *   owner value at the start of its state and clears one field of the object.
 *   Returns the object, or 0 when the class is not loaded or no object could
 *   be made.
 * Evidence: The class is searched by key in the world table D_0021B090 and
 *   func_07E6D8 is the spawn call of the accepted siblings. func_0E9A28
 *   receives the address of a handle in the state, the description and the
 *   object. That the object is a projectile is inferred from the direction and
 *   the owner.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1453F8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1453F8 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mtx {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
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

typedef struct Runtime {
    int owner;
    char trail[0x20];
} Runtime;

typedef struct Obj {
    char pad00[0x58];
    Runtime *runtime;
    char pad5C[0x14];
    int active;
} Obj;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern Vec4 D_0022CB88;
extern ObjectPool *D_0021B090;
extern Sound *D_003A70CC;

extern float sqrtf(float x);
extern Obj *func_07E6D8(Class *cls, unsigned int key, Mtx *m, int flags);
extern char D_00230AA8[];
extern int func_0E9A28(void *trail, void *desc, Obj *o, int a, int b, int c);
extern void func_082B38(Obj *o, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch, float near, float far);

static inline void Copy3(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

    if (!(len < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void SetAffine(Mtx *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->w.w = 1.0f;
}

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->count; i++) {
        if (D_0021B090->classes[i].key == key)
            return &D_0021B090->classes[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, Mtx *m)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_07E6D8(cls, key, m, 0xFF);
}

static inline void PlaySound(Obj *o, Sound *sound)
{
    if (sound != 0)
        func_082B38(o, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void CompleteBasis(Mtx *m, Vec4 *up)
{
    Cross(&m->x, up, &m->z);
    m->x.w = 0.0f;
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
    m->y.w = 0.0f;
}

Obj *func_1453F8(Vec4 *dir, Vec4 *pos, int owner)
{
    Mtx m;
    Obj *o;
    Runtime *rt;

    Copy3(&m.z, dir);
    Copy3(&m.w, pos);
    CompleteBasis(&m, &D_0022CB88);
    SetAffine(&m);
    o = Create(0x0D71F6C0, &m);
    if (o == 0)
        return 0;
    PlaySound(o, D_003A70CC);
    rt = o->runtime;
    func_0E9A28(rt->trail, D_00230AA8, o, 1, 1, 1);
    rt->owner = owner;
    o->active = 0;
    return o;
}
