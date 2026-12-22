/* RAC5 role
 * Symbol: func_21C070
 * Name: PlaceMine
 * Kind: inferred
 * Subsystem: Weapons / Mines
 * Confidence: medium
 * Behavior: Creates a placed weapon object at a matrix; the class depends on
 *   the weapon level. It straightens the matrix, links the object to the owner
 *   of the weapon, looks for the surface below it and moves the object onto
 *   it. It attaches the object to the thing it landed on when that can carry
 *   it, and chooses the state and lifetime. When no object can be made it
 *   retries once with level 1.
 * Evidence: func_0844E0 creates an object of a class in D_0024FC50,
 *   func_021658 looks for the surface along the inverted up axis, func_134E80
 *   stores the attachment and func_21CCC0 sets a state. The kind of weapon is
 *   inferred from the placement on the ground, the lifetimes and the check
 *   with func_025720.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x21C070; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x21C070 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Class;

typedef struct {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} ObjectPool;

typedef struct {
    char pad00[0xF8];
    int player;
} Owner;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} Settings;

typedef struct {
    char pad00[0x10];
    Settings *settings;
} Model;

typedef struct {
    Matrix matrix;
    Model *model;
} Base;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} Body;

typedef struct {
    Owner *owner;
    Body body;
    char trail[0x54];
    int level;
    int hits;
    Base *base;
    char attachment[0x60];
    unsigned char armed;
    unsigned char fired;
} MineData;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    MineData *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float lifetime;
} Mine;

typedef struct {
    char pad00[0x58];
    Owner **data;
} Weapon;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[2];
    Base *base;
    int kind;
    char pad18[8];
} SurfaceHit;

typedef struct {
    SurfaceHit hit;
    Vec4 start;
    Vec4 direction;
    float distance;
} Probe;

extern ObjectPool *D_0024FC50;

extern float sqrtf(float x);
extern int func_021658(float reach, float *distance, SurfaceHit *hit, const Vec4 *start, const Vec4 *direction, unsigned int filterMask, unsigned int filterValue, unsigned int rejectFlags);
extern int func_025720(int slot, int player);
extern Mine *func_0844E0(Class *cls, unsigned int key, Matrix *matrix, int flags);
extern void func_134E80(void *attachment, Base *base);
extern void func_20A5E0(void *trail, Mine *mine, int kind);
extern void func_21CCC0(Mine *mine, int state);

static __inline__ void Cross(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Orthonormalize(Matrix *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

static __inline__ void AddScaled(Vec4 *d, const Vec4 *a, const Vec4 *b, float scale)
{
    d->x = a->x + b->x * scale;
    d->y = a->y + b->y * scale;
    d->z = a->z + b->z * scale;
}

static __inline__ void Negate(Vec4 *d, const Vec4 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ int IsUnit(const Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 1e-05f;
}

static __inline__ void SetSolid(Body *body, int solid)
{
    if (solid)
        body->flags &= ~8;
    else
        body->flags |= 8;
}

static __inline__ Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->classes[i].key == key)
            return &D_0024FC50->classes[i];
    }
    return 0;
}

static __inline__ Mine *Create(unsigned int key, Matrix *matrix)
{
    Class *cls = FindClass(key);

    if (cls == 0)
        return 0;
    return func_0844E0(cls, key, matrix, 0xFF);
}

Mine *func_21C070(Weapon *weapon, const Matrix *placement, unsigned int level, int retry)
{
    Owner *owner = *weapon->data;
    unsigned int key;
    Matrix matrix;
    Probe probe;
    Mine *mine;

    if (level >= 3)
        key = 0x7C7A2E3F;
    else
        key = 0x9412C3E8;
    CopyMatrix(&matrix, placement);
    Orthonormalize(&matrix);
    mine = Create(key, &matrix);
    if (mine == 0) {
        if (!retry)
            func_21C070(weapon, placement, 1, 1);
    } else {
        MineData *data = mine->data;

        func_20A5E0(data->trail, mine, 0);
        mine->data->owner = owner;
        mine->flags &= ~0x400;
        data->level = level;
        data->armed = 0;
        data->hits = 0;
        data->fired = 0;
        mine->state = 0;
        probe.distance = 50.0f;
        AddScaled(&probe.start, &matrix.position, &matrix.up, 0.3f);
        probe.hit.kind = 0;
        Negate(&probe.direction, &matrix.up);
        SetSolid(&data->body, 0);
        if (!func_021658(10.0f, &probe.distance, &probe.hit, &probe.start, &probe.direction, 0x28, 0, 0) || (probe.hit.flags & 4) || probe.hit.kind == 0) {
            data->base = 0;
            mine->lifetime = 0.0f;
            func_21CCC0(mine, 5);
            SetSolid(&data->body, 1);
            return mine;
        }
        AddScaled(&mine->matrix.position, &mine->matrix.position, &probe.direction, probe.distance - 0.3f);
        if (probe.hit.kind == 2) {
            Base *base = probe.hit.base;

            if ((base->model->settings->flags & 8) && (unsigned char)IsUnit(&base->matrix.right) && (unsigned char)IsUnit(&base->matrix.up) && (unsigned char)IsUnit(&base->matrix.forward)) {
                data->base = base;
                func_134E80(data->attachment, base);
            } else {
                data->base = 0;
            }
        } else {
            data->base = 0;
        }
        if (!func_025720(13, owner->player) && data->level != 0) {
            func_21CCC0(mine, 3);
            mine->lifetime = 150.0f;
        } else {
            func_21CCC0(mine, 1);
            mine->lifetime = 180.0f;
        }
        SetSolid(&data->body, 1);
    }
    return mine;
}
