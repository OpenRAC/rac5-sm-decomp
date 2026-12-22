/* RAC5 role
 * Symbol: func_1DB788
 * Name: CreateBeaconOnFrame
 * Kind: descriptive
 * Subsystem: Effects / Placed object
 * Confidence: medium
 * Behavior: Takes an owner, a point and an optional target frame. Builds a
 *   matrix at the point from a random horizontal direction and the reference
 *   vector D_0022CE08, and creates an object of class record 0xD0F68F21 with
 *   it. Stores the owner in the object state; when the target frame has flag 8
 *   in its definition and three unit axes, it also stores the frame, a copy of
 *   its axes and the pose of the object relative to it, otherwise it clears
 *   the target. Returns the object or 0.
 * Evidence: The class records are searched by key in D_0021BD50 and
 *   func_082E40 creates the object. func_129ED0 is the copy of a 4x4 matrix
 *   into a 4x3 one. The state layout matches LEVEL_01:0x1C5D48, the update
 *   that expires the object and makes it follow its target. The original class
 *   name is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1DB788; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1DB788 */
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

extern Vec4 D_0022CE08;
extern Registry *D_0021BD50;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern Obj *func_082E40(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void func_129ED0(float *dst, Frame *src);
extern void func_12CBC8(Matrix *out, Frame *model, int part);
extern void func_12E450(float *out, Obj *a, Matrix *b);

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
    float w = 1.0f;
    float y = position->y;
    float x = position->x;
    float z = position->z;

    m->w.w = w;
    m->w.x = x;
    m->w.y = y;
    m->w.z = z;
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0021BD50->count; i++) {
        if (D_0021BD50->entries[i].key == key)
            return &D_0021BD50->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int key, Matrix *m)
{
    Entry *entry = FindEntry(key);

    if (entry == 0)
        return 0;
    return func_082E40(entry, key, m, 0xFF);
}

static inline int IsUnit(Vec4 *v)
{
    return fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 9.999999747378752e-06f;
}

Obj *func_1DB788(void *owner, Vec4 *position, Frame *target)
{
    Matrix m;
    Matrix parent;
    float angle;
    Obj *o;
    State *state;

    angle = (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927410125732f;
    m.z.x = cosf(angle);
    m.z.z = sinf(angle);
    m.z.y = 0.0f;
    CompleteBasis(&m, &D_0022CE08);
    SetPosition(&m, position);
    o = Create(0xD0F68F21, &m);
    if (o != 0) {
        state = o->state;
        state->owner = owner;
        if (target != 0 && (target->model->definition->flags & 8)
            && (unsigned char)IsUnit(&target->x) && (unsigned char)IsUnit(&target->y) && (unsigned char)IsUnit(&target->z)) {
            state->target = target;
            func_129ED0(state->model, target);
            func_12CBC8(&parent, state->target, 0);
            func_12E450(state->offset, o, &parent);
        } else {
            state->target = 0;
        }
    }
    return o;
}
