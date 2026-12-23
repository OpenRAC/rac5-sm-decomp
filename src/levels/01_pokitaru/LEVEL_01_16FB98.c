/* RAC5 role
 * Symbol: func_16FB98
 * Name: CreateShot
 * Kind: descriptive
 * Subsystem: Weapons / Shots
 * Confidence: medium
 * Behavior: Creates a shot object at a position with a matrix built from a
 *   direction and fills its state with the owner id, a point three units ahead
 *   of the owner, the damage, the kind and the start timers. Returns the
 *   object, or 0 when the class is missing or the creation fails.
 * Evidence: func_07C558 is the accepted object creation call with a class
 *   entry, an id and a matrix; the class table D_00206D90 is searched for
 *   0xB932F1EF. The accepted LEVEL_16:0x14DB30 is the multiplayer version of
 *   the same function. The weapon that uses the two model ids is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x16FB98; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x16FB98 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    int owner;
    Vec3 aim;
    Vec3 previous;
    int link;
    char pad20[0x10];
    Vec3 offset;
    int damage;
    int source;
    char pad44[8];
    float alpha;
    float size;
    int time;
    char pad58[4];
    unsigned int kind;
    float scale;
    char pad64[0x38];
    unsigned char hit;
    unsigned char bounced;
    unsigned char fading;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    State *data;
    char pad5C[8];
    unsigned int flags;
    unsigned int mask;
    char pad6C[4];
    int timer;
} Obj;

extern Registry *D_00206D90;
extern Vec3 D_00217E78;
extern Vec3 D_00217E88;

extern float sqrtf(float x);
extern Obj *func_07C558(Entry *entry, unsigned int id, Matrix *matrix, int slot);
extern void func_171C70(Obj *o, float scale);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Entry *FindEntry(unsigned int id)
{
    Registry *registry = D_00206D90;
    unsigned int i;

    for (i = 0; i < registry->count; i++) {
        if (registry->entries[i].id == id)
            return &registry->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_id, unsigned int id, Matrix *matrix)
{
    Entry *entry = FindEntry(class_id);

    if (entry == 0)
        return 0;
    return func_07C558(entry, id, matrix, 0xFF);
}

static inline unsigned int ShotId(unsigned char light)
{
    return !light ? 0x7E9CC249 : 0xB932F1EF;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void CrossAxes(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float ax = a->x;
    float ay = a->y;
    float az = a->z;
    float bx = b->x;
    float by = b->y;
    float bz = b->z;

    out->x = ay * bz - az * by;
    out->y = az * bx - ax * bz;
    out->z = ax * by - ay * bx;
}

static inline void Build(Matrix *m, const Vec4 *position, const Vec3 *dir)
{
    Copy4(&m->pos, position);
    m->pos.w = 1.0f;
    Copy((Vec3 *)&m->forward, dir);
    CrossAxes((Vec3 *)&m->right, &D_00217E88, (Vec3 *)&m->forward);
    CrossAxes((Vec3 *)&m->up, (Vec3 *)&m->forward, (Vec3 *)&m->right);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

Obj *func_16FB98(Obj *owner, int source, Vec4 *position, Vec3 *direction, int damage, unsigned int kind)
{
    int id = owner->data->owner;
    Vec3 front;
    Matrix matrix;
    Vec3 start;
    Vec3 aim;
    Obj *shot;
    State *state;

    Copy(&front, direction);
    Build(&matrix, position, direction);
    shot = Create(0xB932F1EF, kind >= 3 ? 0x7E9CC249 : 0xB932F1EF, &matrix);
    if (shot == 0)
        return 0;
    Copy(&start, (Vec3 *)&matrix.pos);
    start.y += 0.25f;
    start.y -= 0.08000000566244125f;
    Scale(&aim, (Vec3 *)&owner->matrix.forward, 3.0f);
    Add(&aim, (Vec3 *)&owner->matrix.pos);
    Copy((Vec3 *)&shot->matrix.pos, &start);
    Copy((Vec3 *)&shot->matrix.forward, &front);
    Normalize((Vec3 *)&shot->matrix.forward);
    Cross((Vec3 *)&shot->matrix.right, &D_00217E88, (Vec3 *)&shot->matrix.forward);
    shot->matrix.right.w = 0.0f;
    Normalize((Vec3 *)&shot->matrix.right);
    Cross((Vec3 *)&shot->matrix.up, (Vec3 *)&shot->matrix.forward, (Vec3 *)&shot->matrix.right);
    shot->matrix.up.w = 0.0f;
    func_171C70(shot, 0.10000000149011612f);
    state = shot->data;
    state->owner = id;
    Copy(&state->aim, &aim);
    Copy(&state->offset, &D_00217E78);
    Copy(&state->previous, &D_00217E78);
    state->source = source;
    state->damage = damage;
    state->kind = kind;
    state->scale = 0.10000000149011612f;
    state->size = 0.30000001192092896f;
    state->alpha = 255.0f;
    state->time = 0;
    state->hit = 0;
    state->fading = 0;
    state->bounced = 0;
    state->link = -1;
    shot->timer = 0;
    shot->state = 0;
    shot->mask = 0xFFFFFFFF;
    shot->flags |= 0x4400;
    return shot;
}
