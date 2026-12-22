/* RAC5 role
 * Symbol: func_192970
 * Name: SpawnTiedEffect
 * Kind: descriptive
 * Subsystem: Effects / Object creation
 * Confidence: high
 * Behavior: Creates one of two objects, chosen by a random bit, at a given
 *   point with a random heading around the reference up vector, stores the
 *   owner in its state and plays a sound. When a target frame is given, its
 *   model allows it and its three axes have unit length, the object is tied to
 *   that frame and its offset is computed; otherwise the link is cleared.
 *   Returns the object or 0.
 * Evidence: func_0844E0 receives one of two keys selected from rand,
 *   D_0024FC50 is searched for the class record, func_088940 is called with
 *   the record returned by func_024AB8 for index 7, and func_134E80,
 *   func_137BB8 and func_139440 fill the tie to the target. The names of the
 *   two objects are unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x192970; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x192970 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Definition {
    char pad00[0x3C];
    unsigned int flags;
} Definition;

typedef struct ModelClass {
    char pad00[0x10];
    Definition *definition;
} ModelClass;

typedef struct Frame {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
    ModelClass *model;
} Frame;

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

typedef struct State {
    void *owner;
    char pad04[0x20];
    Frame *target;
    float model[12];
    float offset[12];
} State;

typedef struct Obj {
    char pad00[0x58];
    State *state;
} Obj;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern Vec4 D_00261B08;
extern Registry *D_0024FC50;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern Obj *func_0844E0(Entry *entry, unsigned int key, Matrix *m, int flags);
extern unsigned int func_024AB8(unsigned int index);
extern void func_088940(Obj *object, Sound *sound, void **handle, int loop, int a, int b, int c, int d,
                        float volume, float pitch, float near, float far);
extern void func_134E80(float *dst, Frame *src);
extern void func_137BB8(Matrix *out, Frame *model, int part);
extern void func_139440(float *out, Obj *a, Matrix *b);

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

static inline void SetLastColumn(Matrix *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->w.w = 1.0f;
}

static inline void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void SetPosition(Matrix *m, Vec4 *position)
{
    Set(&m->w, position->x, position->y, position->z, 1.0f);
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->entries[i].key == key)
            return &D_0024FC50->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_key, unsigned int key, Matrix *m)
{
    Entry *entry = FindEntry(class_key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, key, m, 0xFF);
}

static inline int IsUnit(Vec4 *v)
{
    return fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 9.999999747378752e-06f;
}

static inline void PlaySound(Obj *object, Sound *sound)
{
    if (sound != 0)
        func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline unsigned int PickKey(void)
{
    if ((rand() >> 30) == 0)
        return 0xD65CC638;
    return 0x4F559782;
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

Obj *func_192970(void *owner, Vec4 *position, Frame *target)
{
    Vec4 heading;
    Matrix m;
    Matrix parent;
    float angle;
    unsigned int key;
    Obj *o;
    State *state;

    key = PickKey();
    angle = (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927410125732f;
    heading.x = cosf(angle);
    heading.z = sinf(angle);
    heading.y = heading.w = 0.0f;
    Copy(&m.z, &heading);
    CompleteBasis(&m, &D_00261B08);
    SetLastColumn(&m);
    SetPosition(&m, position);
    o = Create(0x850FA0B4, key, &m);
    if (o != 0) {
        state = o->state;
        state->owner = owner;
        PlaySound(o, (Sound *)func_024AB8(7));
        if (target != 0 && (target->model->definition->flags & 8)
            && (unsigned char)IsUnit(&target->x) && (unsigned char)IsUnit(&target->y) && (unsigned char)IsUnit(&target->z)) {
            state->target = target;
            func_134E80(state->model, target);
            func_137BB8(&parent, state->target, 0);
            func_139440(state->offset, o, &parent);
        } else {
            state->target = 0;
        }
    }
    return o;
}
