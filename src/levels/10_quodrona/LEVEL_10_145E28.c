/* RAC5 role
 * Symbol: func_145E28
 * Name: LaunchTracerProjectile
 * Kind: descriptive
 * Subsystem: Projectiles / Creation
 * Confidence: high
 * Behavior: Creates a projectile of the class with key 0xB5E76E00 at a
 *   position, oriented along a direction, stores a velocity along that
 *   direction scaled by the frame step and the owner in its state, then
 *   attaches four particle streams to it and emits four bursts at the start
 *   position. Returns the object or 0 when it cannot be created.
 * Evidence: func_07CB88 is called with the record found in D_0020F9F0 for
 *   the key, func_026708 divides 30 to give the step used for the speed, and
 *   func_0DE768 and func_0DC668 receive the object and the position with
 *   colors and sizes. The name of the weapon is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x145E28; one complete USA placement
 */

/* LEVEL_10.REL:0x145E28 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    Vec3 velocity;
    void *owner;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
    char pad5C[0x14];
    float age;
} Obj;

extern Registry *D_0020F9F0;
extern Vec3 D_00220E08;
extern float D_00220DF8[];
extern int D_0020FE74;
extern int D_0020FE78;
extern int D_0020FE7C;

extern float func_026708(void);
extern Obj *func_07CB88(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void *memset(void *p, int c, int n);
extern void func_0DE768(float size, int stream, float pitch, unsigned int color, Obj *target, float f14, Vec4 *pos, int extra, float f15, float f16);
extern void func_0DC668(int kind, const Vec3 *position, const float *basis, float f0, float f1, unsigned int color, unsigned int alternate_color, float f2, float f3, float f4, void *matrix, int mode, int tag);

static inline void Cross(Vec4 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Copy34(Vec4 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void SetLastColumn(Matrix *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->w.w = 1.0f;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0020F9F0->count; i++) {
        if (D_0020F9F0->entries[i].key == key)
            return &D_0020F9F0->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_key, unsigned int key, Matrix *m)
{
    Entry *entry = FindEntry(class_key);

    if (entry == 0)
        return 0;
    return func_07CB88(entry, key, m, 0xFF);
}

Obj *func_145E28(void *owner, Vec3 *position, Vec3 *direction)
{
    Matrix m;
    Vec4 offset;
    float speed;
    float step;
    Obj *o;
    State *state;

    step = 30.0f / func_026708();
    Copy34(&m.z, direction);
    Copy34(&m.y, &D_00220E08);
    Cross(&m.x, &D_00220E08, direction);
    SetLastColumn(&m);
    Copy34(&m.w, position);
    speed = 25.0f / step;
    o = Create(0xB5E76E00, 0xB5E76E00, &m);
    if (o != 0) {
        state = o->state;
        Scale(&state->velocity, direction, speed);
        o->age = 0.0f;
        state->owner = owner;
        memset(&offset, 0, sizeof(offset));
        func_0DE768(0.5f, D_0020FE74, 0.3f, 0xFF4080FF, o, -1.0f, &offset, 0, 0.0f, 0.0f);
        func_0DE768(0.15f, D_0020FE78, 0.0f, 0xFFFFFFFF, o, -1.0f, &offset, 0, 0.0f, 0.0f);
        func_0DE768(0.25f, D_0020FE7C, -0.6f, 0xFF4080FF, o, -1.0f, &offset, 0, 0.0f, 0.0f);
        func_0DE768(0.25f, D_0020FE7C, 0.6f, 0xFF4080FF, o, -1.0f, &offset, 0, 0.0f, 0.0f);
        func_0DC668(0, position, D_00220DF8, 0.0f, 0.3f, 0xFF4080FF, 0x204080, 0.28f, 0.0f, 0.2f, 0, 1, 11);
        func_0DC668(0, position, D_00220DF8, 0.0f, 0.25f, 0xFF4080FF, 0x204080, 0.28f, 0.0f, -0.1f, 0, 1, 9);
        func_0DC668(0, position, D_00220DF8, 0.0f, 0.28f, 0xFF4080FF, 0xFF4080FF, 0.14f, 0.0f, 0.2f, 0, 1, 11);
        func_0DC668(1, position, D_00220DF8, 0.0f, 0.5f, 0xFF4080FF, 0x204080, 0.28f, 0.0f, -0.1f, 0, 3, 9);
    }
    return o;
}
