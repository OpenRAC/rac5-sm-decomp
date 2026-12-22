/* RAC5 role
 * Symbol: func_136708
 * Name: SpawnObjectFacing
 * Kind: descriptive
 * Subsystem: Objects / Spawning
 * Confidence: medium
 * Behavior: Builds a matrix whose forward axis is the given direction and
 *   whose position is the given point, completing the other two axes from a
 *   fixed up vector. It creates an object of one fixed class with that matrix,
 *   plays a sound on it when the sound record is loaded, stores the third
 *   parameter in the runtime block of the object and returns the object, or 0
 *   when the class or the object is missing.
 * Evidence: The class key is searched in the table of D_001D7A10,
 *   func_076C50 creates an object of a class with a matrix and func_07B0B0
 *   starts the sound record D_0035D680 with four values of that record. The
 *   name of the class and the meaning of the stored value are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x136708; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x136708 */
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
    char pad00[0xC];
    int owner;
} Runtime;

typedef struct Obj {
    char pad00[0x58];
    Runtime *runtime;
} Obj;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern Vec4 D_001E8C08;
extern ObjectPool *D_001D7A10;
extern Sound *D_0035D680;

extern float sqrtf(float x);
extern Obj *func_076C50(Class *cls, unsigned int key, Mtx *m, int flags);
extern void func_07B0B0(Obj *o, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch, float near, float far);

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

    for (i = 0; i < D_001D7A10->count; i++) {
        if (D_001D7A10->classes[i].key == key)
            return &D_001D7A10->classes[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, Mtx *m)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_076C50(cls, key, m, 0xFF);
}

static inline void PlaySound(Obj *o, Sound *sound)
{
    if (sound != 0)
        func_07B0B0(o, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void CompleteBasis(Mtx *m, Vec4 *up)
{
    Cross(&m->x, up, &m->z);
    m->x.w = 0.0f;
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
    m->y.w = 0.0f;
}

Obj *func_136708(Vec4 *dir, Vec4 *pos, int owner)
{
    Mtx m;
    Obj *o;

    Copy3(&m.z, dir);
    Copy3(&m.w, pos);
    CompleteBasis(&m, &D_001E8C08);
    SetAffine(&m);
    o = Create(0x3026F4E7, &m);
    if (o == 0)
        return 0;
    PlaySound(o, D_0035D680);
    o->runtime->owner = owner;
    return o;
}
