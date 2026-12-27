/* RAC5 role
 * Symbol: func_109D98
 * Name: UpdateFlyers
 * Kind: inferred
 * Subsystem: Giant Clank / Flying enemies and shots
 * Confidence: medium
 * Behavior: Goes through every pool of a group of flying objects. For each
 *   object it runs the class callbacks, rebuilds the matrix from the parent
 *   and the local rotation, and removes the object when its health is used up,
 *   with an explosion unless a flag suppresses it. Objects that stay alive are
 *   entered in the light grid or in the list of large lights, get their
 *   sideways drift, a damped spring for the trail length, the last two trail
 *   points, their loop sound and a tint that fades in. Afterwards all trails
 *   are drawn in one packet, then the engine flames.
 * Evidence: D_0016FF50 holds the class callbacks, func_0F6E90 starts an
 *   effect at a position with a radius, func_1099D8 releases an object,
 *   D_002F3D98 is the light grid that other effects also fill, func_12B2C0 and
 *   func_12B488 start and stop a sound with a range from D_002F2FE0,
 *   func_13ECD8 and func_13ECF8 open and close a packet of trails and
 *   func_12A4C0 draws a flame. The names of the parts are guesses from this
 *   use.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x10B018
 */

/* LEVEL_15.REL:0x10B018 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    union {
        struct {
            float x;
            float y;
        };
        Vec2 xy;
    };
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 pos;
} Matrix;

typedef struct {
    char pad00[0x24];
    Vec3 pos;
} Voice;

typedef struct {
    Voice *voice;
    void *next;
    void *prev;
} VoiceLink;

typedef struct {
    char data[0x84];
} Flame;

typedef struct {
    char data[0x30];
} Trail;

typedef struct Flyer Flyer;

struct Flyer {
    Flyer *next;
    int kind;
    char pad08[0x4C];
    float axes[12];
    Matrix matrix;
    float turn[4];
    Vec3 offset;
    unsigned char flags;
    char padD1;
    short burst;
    char state[0x144];
    float scale;
    float age;
    float health;
    float shield;
    float tint;
    char pad22C[8];
    char body[4];
    Trail trail;
    Vec3 old_tail;
    Vec3 old_axis;
    Vec3 tail;
    Vec3 axis;
    char pad298[8];
    float stretch;
    float stretch_speed;
    float stretch_target;
    Flame flame;
    float drift_side;
    float drift_up;
    char pad338[0xAC];
    VoiceLink voice;
};

typedef struct {
    Flyer *active;
    Flyer *unused;
} FlyerList;

typedef struct FlyerPool {
    struct FlyerPool *next;
    char pad04[8];
    FlyerList *list;
    int count;
} FlyerPool;

typedef struct {
    char pad00[8];
    FlyerPool *pools;
} FlyerGroup;

typedef struct {
    void (*create)(Flyer *flyer);
    void (*remove_any)(Flyer *flyer);
    void (*start)(Flyer *flyer);
    void (*remove)(Flyer *flyer);
    void (*move)(Flyer *flyer);
    void (*update)(Flyer *flyer);
    void (*finish)(Flyer *flyer);
} FlyerClass;

typedef struct {
    FlyerClass *classes;
    int count;
} FlyerClassList;

typedef struct {
    char pad00[8];
    float width;
    float width_range;
    char points[4];
} TrailStyle;

typedef struct {
    Vec3 pos;
    float radius;
    int kind;
    void *source;
} Record;

typedef struct {
    Record *records;
    int count;
} Cell;

typedef struct {
    Vec3 axis_x;
    Vec3 axis_y;
    Vec3 normal;
    char pad24[0xD4];
    Cell *cells;
} Grid;

typedef struct {
    char pad00[0x174];
    Record *records;
    int record_count;
} Lighting;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int voice_count;
    float range;
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad14[0x14];
    float volume;
} SoundInfo;

typedef struct {
    float axes[12];
    Vec3 pos;
} Listener;

#define GRID_MIN_X -96.0f
#define GRID_MIN_Y -48.0f

extern TrailStyle D_0015C808;
extern SoundInfo D_0015D5C8[];
extern Vec3 D_0016FF10;
extern FlyerClassList D_0016FF50;
extern Listener D_00177D78;
extern const float D_002EF6D8;
extern float D_002EF874;
extern char D_002EFA00[];
extern SoundGroup D_002F2FE0[];
extern Lighting D_002F3D20;
extern Grid D_002F3D98;

extern float fabsf(float x);
extern void func_0E8948(Matrix *out, float *turn);
extern void func_0EABF0(Vec3 *out, Matrix *matrix, Vec3 *point);
extern void func_0EC3A0(Matrix *out, float *a, Matrix *b);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_0F6E90(int index, int n, Vec3 *pos, float radius);
extern void func_0FCF38(float *axes, char *state);
extern void func_1099D8(Flyer *flyer);
extern void func_109C18(Flyer *flyer);
extern void func_12A1A0(Flame *flame, void *style);
extern void func_12A4C0(Flame *flame, void *style, Matrix *matrix, Vec3 *drift);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_13EB68(Trail *trail, TrailStyle *style, float stretch);
extern int func_13ECD8(int count);
extern void func_13ECF8(TrailStyle *style, int count);
extern int func_0D0728(int out, Trail *trail, char *points, int count, Vec3 *right, Vec3 *up, Vec3 *front, Vec3 *tail, float width);

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Negate(Vec3 *d, const Vec3 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
}

static inline float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline Vec3 GetDrift(const Flyer *flyer)
{
    Vec3 v = { flyer->drift_side, flyer->drift_up };

    return v;
}

static inline void Store(Record *record, const Vec3 *pos, void *source, float radius, int kind)
{
    record->pos = *pos;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static inline void AddToGrid(const Vec3 *pos, void *source, float radius, int kind, Grid *grid)
{
    float across = Dot(pos, &grid->axis_x);
    float along = Dot(pos, &grid->axis_y);
    int x = (int)((across - GRID_MIN_X) * 0.0833333358168602f);
    int y = (int)((along - GRID_MIN_Y) * 0.0833333358168602f);
    Cell *cell;

    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &grid->cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static inline void AddToList(const Vec3 *pos, void *source, float radius, int kind)
{
    if (D_002F3D20.record_count < 256) {
        Store(&D_002F3D20.records[D_002F3D20.record_count], pos, source, radius, kind);
        D_002F3D20.record_count++;
    }
}

static inline int IsTrue(unsigned char test)
{
    return test;
}

static inline void MoveTail(Flyer *flyer, Vec3 *point, const Vec3 *front)
{
    Copy(&flyer->old_tail, &flyer->tail);
    Copy(&flyer->old_axis, &flyer->axis);
    func_0EABF0(&flyer->tail, &flyer->matrix, point);
    Negate(&flyer->axis, front);
}

static inline void Play(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *link)
{
    SoundInfo *info = &D_0015D5C8[sound];

    func_12B2C0(sound, group, pos, link, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static inline void UpdateSound(int sound, Vec3 *pos, VoiceLink *link)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    float distance = DistanceSquared(&listener->pos, pos);

    if (link->voice != 0) {
        link->voice->pos = *pos;
        if (distance >= group->range)
            func_12B488(link, sound);
    } else if (distance < group->range) {
        Play(sound, group, pos, link);
    }
}

static inline void Call(void (*callback)(Flyer *flyer), Flyer *flyer)
{
    if (callback != 0)
        callback(flyer);
}

static inline FlyerClass *GetClass(const Flyer *flyer)
{
    return D_0016FF50.classes + flyer->kind;
}

static inline void MoveSpring(float *value, float *speed, float target, float damping)
{
    float offset = *value - target;
    float moved = (*speed + offset * (0.5f * STEP)) * damping;
    float next = moved + offset * damping;

    *value = next + target;
    *speed = moved - next * (0.5f * STEP);
}

static inline float *GetTurn(Flyer *flyer)
{
    return flyer->turn;
}

static inline void Multiply(Matrix *out, float *axes, Matrix *in)
{
    func_0EC3A0(out, axes, in);
}

static inline void SetTransform(Matrix *m, Flyer *flyer)
{
    func_0E8948(m, GetTurn(flyer));
    m->pos = flyer->offset;
}

static inline void GetWorld(Matrix *world, Flyer *flyer)
{
    Matrix local;

    SetTransform(&local, flyer);
    Multiply(world, flyer->axes, &local);
}

static inline void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void MeasureDrift(Flyer *flyer, const Vec3 *old)
{
    Vec3 step;
    Vec3 drift;

    Subtract(&step, old, &flyer->matrix.pos);
    Set(&drift, Dot(&step, &flyer->matrix.right), Dot(&step, &flyer->matrix.up), Dot(&step, &flyer->matrix.front));
    flyer->drift_side = fabsf(drift.x) * 2.0f;
    flyer->drift_up = fabsf(drift.y) * 2.0f;
}

static inline void DrawTrails(FlyerGroup *group, int total)
{
    if (total > 0) {
        int out = func_13ECD8(total);

        if (out != 0) {
            FlyerPool *pool;

            for (pool = group->pools; pool != 0; pool = pool->next) {
                Flyer *flyer;

                for (flyer = pool->list->active; flyer != 0; flyer = flyer->next) {
                    func_13EB68(&flyer->trail, &D_0015C808, flyer->stretch);
                    out = func_0D0728(out, &flyer->trail, D_0015C808.points, 2, &flyer->matrix.right, &flyer->matrix.up, &flyer->matrix.front, &flyer->tail, D_0015C808.width + D_0015C808.width_range * flyer->stretch);
                }
            }
            func_13ECF8(&D_0015C808, total);
        }
    }
}

static inline int UpdateFlyers(FlyerGroup *group)
{
    int total = 0;
    FlyerPool *pool;

    for (pool = group->pools; pool != 0; pool = pool->next) {
        FlyerList *list = pool->list;
        int count = pool->count;
        Flyer *flyer = list->active;
        Flyer **link = &list->active;
        Flyer *next;

        if (flyer != 0) {
            float damping = D_002EF6D8;

            for (; flyer != 0; flyer = next) {
                Vec3 old;
                Matrix world;
                float scale;
                float radius;

                next = flyer->next;
                flyer->age -= 1.0f;
                old = flyer->matrix.pos;
                Call(GetClass(flyer)->move, flyer);
                func_0FCF38(flyer->axes, flyer->state);
                scale = flyer->scale;
                GetWorld(&world, flyer);
                func_0ECD00(&flyer->matrix, 0, &world, flyer->scale, flyer->scale, flyer->scale);
                radius = flyer->shield > 0.0f ? D_002EF874 : 3.0f;
                radius *= scale;
                if (flyer->health <= 0.0f) {
                    if (flyer->flags & 1)
                        goto remove;
                } else {
                    Call(GetClass(flyer)->update, flyer);
                    if (IsTrue(radius < 6.0f))
                        AddToGrid(&flyer->matrix.pos, flyer->body, radius, 31, &D_002F3D98);
                    else
                        AddToList(&flyer->matrix.pos, flyer->body, radius, 31);
                    Call(GetClass(flyer)->finish, flyer);
                    MeasureDrift(flyer, &old);
                    func_12A1A0(&flyer->flame, D_002EFA00);
                    MoveSpring(&flyer->stretch, &flyer->stretch_speed, flyer->stretch_target, damping);
                    MoveTail(flyer, &D_0016FF10, &world.front);
                    UpdateSound(21, &flyer->matrix.pos, &flyer->voice);
                    flyer->tint = Min(flyer->tint + 0.24f, 1.0f);
                    link = &flyer->next;
                    continue;
                }
                func_0F6E90(5, flyer->burst, &flyer->matrix.pos, radius);
                func_109C18(flyer);
            remove:
                func_1099D8(flyer);
                count--;
                *link = next;
                flyer->next = list->unused;
                list->unused = flyer;
            }
        }
        pool->count = count;
        total += count;
    }
    return total;
}

static inline void DrawFlames(FlyerGroup *group)
{
    FlyerPool *pool;

    for (pool = group->pools; pool != 0; pool = pool->next) {
        Flyer *flyer;

        for (flyer = pool->list->active; flyer != 0; flyer = flyer->next) {
            Vec3 drift = GetDrift(flyer);

            func_12A4C0(&flyer->flame, D_002EFA00, &flyer->matrix, &drift);
        }
    }
}

void func_109D98(FlyerGroup *group)
{
    int total = UpdateFlyers(group);

    DrawTrails(group, total);
    DrawFlames(group);
}
