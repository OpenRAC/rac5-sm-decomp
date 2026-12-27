/* RAC5 role
 * Symbol: func_10D968
 * Name: UpdateTurrets
 * Kind: descriptive
 * Subsystem: Giant Clank / Turrets
 * Confidence: medium
 * Behavior: Updates every turret of a group: runs its state callbacks, lets
 *   its three mounts track and fire, kicks its rotation when one of them
 *   fired, rebuilds its two matrices, files six points of its body in the
 *   position grid, moves its spring, its two trails and its loop sound, and
 *   fades it in. A turret without health awards its score once, bursts and is
 *   returned to the free list. The trails of all remaining turrets are then
 *   drawn in one batch.
 * Evidence: The record is the one built by the constructor LEVEL_15:10EB08,
 *   and the pool, grid, sound and trail code matches the flyer update
 *   LEVEL_15:109D98. func_0FF868 and func_0FF0B0 are the mount functions, and
 *   D_00170198 holds the callbacks by class and state. The name turret is
 *   inferred from the three guns fixed to the body.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x10EC28
 */

/* LEVEL_15.REL:0x10EC28 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 pos;
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    char pad18[0x0C];
    Vec3 pos;
} Voice;

typedef struct {
    Voice *voice;
    void *next;
    void *previous;
} VoiceLink;

typedef struct {
    char pad00[0x30];
    Vec3 old_tail;
    Vec3 old_axis;
    Vec3 tail;
    Vec3 axis;
    char pad60[8];
} Trail;

typedef struct {
    char data[0x30];
} Mount;

typedef struct {
    char data[0xCC];
} Gun;

typedef struct {
    char data[0x250];
} Actor;

typedef struct {
    int kind;
    char pad04[0x54];
    Vec3 muzzles[3];
    char pad7C[0x94];
    float recoil;
} Config;

typedef struct {
    float value;
    float speed;
    float target;
} Spring;

typedef struct Turret Turret;

struct Turret {
    Turret *next;
    int state;
    unsigned char quiet;
    unsigned char flag_09;
    unsigned char armed;
    char pad0B[0x31];
    Matrix basis;
    Matrix rotation;
    Matrix matrix;
    Matrix model_matrix;
    char queue[0x110];
    char pad20C[0x24];
    float scale;
    float age;
    float health;
    char pad23C[4];
    float fade;
    Mount mounts[3];
    Config *config;
    const void *link;
    void *animation;
    Trail trails[2];
    Spring stretch;
    int number;
    char recoil[0x24];
    char sway[0x1C];
    VoiceLink voice;
};

typedef struct {
    void (*callback[7])(Turret *turret);
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    Turret *active;
    Turret *unused;
} TurretList;

typedef struct Pool {
    struct Pool *next;
    char pad04[8];
    TurretList *list;
    int count;
} Pool;

typedef struct {
    char pad00[8];
    Pool *pools;
} Group;

typedef struct {
    Vec3 pos;
    float radius;
    int kind;
    const void *source;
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
    char pad00[0x78];
    Grid grid;
} Lighting;

typedef struct {
    void *sound;
    void *next;
    void *previous;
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

typedef struct {
    char pad00[8];
    float width;
    float width_range;
    char points[4];
} TrailStyle;

typedef struct {
    char pad00[0x60];
    float model_scale;
    char pad64[0x8C];
    char animations[4];
} TurretSystem;

#define GRID_MIN_X -96.0f
#define GRID_MIN_Y -48.0f

extern TrailStyle D_0015CB28;
extern SoundInfo D_0015D5C8[];
extern Vec3 D_001700A8;
extern Vec3 D_001700C8[2];
extern Vec3 D_00170108[6];
extern const float D_00170150[6];
extern StateSet D_00170198[];
extern Listener D_00177D78;
extern const float D_002EFA40;
extern Gun D_002EFB80[3];
extern TurretSystem D_002EFDE8;
extern Actor D_002F0360[3];
extern SoundGroup D_002F2FE0[];
extern Lighting D_002F3D20;

extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_0D0728(int out, Trail *trail, char *points, int count, Vec3 *right, Vec3 *up, Vec3 *front, Vec3 *tail, float width);
extern void func_0EABF0(Vec3 *out, Matrix *matrix, Vec3 *point);
extern void func_0EAD10(Vec3 *out, Matrix *matrix, Vec3 *points, int count);
extern void func_0EB6D0(Vec3 *out, Matrix *matrix, Vec3 *direction, int unused);
extern void func_0EB828(Vec3 *out, Matrix *matrix, Vec3 *point, int unused);
extern void func_0EC3A0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0EC5C0(Matrix *out, Matrix *a, Matrix *b);
extern void func_0EC9F8(Matrix *out, void *unused, const Matrix *in, float x, float y, float z);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_0ECE10(int flag, Matrix *matrix, float x, float y, float z);
extern void func_0F6E90(int index, int number, Vec3 *pos, float radius);
extern void func_0FCF38(Matrix *out, char *queue);
extern void func_0FD8B0(Matrix *out, char *preset, float step);
extern void func_0FD978(char *preset, Vec3 *axis, Vec3 *direction, float amount);
extern void func_0FDA50(Matrix *out, char *preset);
extern void func_0FF0B0(Mount *mount, Gun *gun, Actor *actor, Vec3 *muzzle, Matrix *from, Matrix *to, void *animation);
extern int func_0FF868(Matrix *out, Mount *mounts, Gun *guns, Actor *actors, Vec3 *muzzles, Matrix *from, Matrix *to, void *animation);
extern void func_10D670(Turret *turret);
extern void func_10D808(Turret *turret);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_13B630(void *animations);
extern void func_13EB68(Trail *trail, TrailStyle *style, float stretch);
extern int func_13ECD8(int count);
extern void func_13ECF8(TrailStyle *style, int count);

static inline void Call(Turret *turret, int slot)
{
    StateSet *set = &D_00170198[turret->config->kind];
    State *state = &set->states[turret->state];

    if (state->callback[slot])
        state->callback[slot](turret);
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static inline unsigned char Normalize(Vec3 *out, const Vec3 *in)
{
    float squared = Dot(in, in);
    float inverse;

    if (squared < 2.384185791015625e-7f)
        return 0;
    inverse = 1.0f / Sqrt(squared);
    Scale(out, inverse, in);
    return 1;
}

static inline void NormalizeFast(Vec3 *out, const Vec3 *in)
{
    float inverse = 1.0f / Sqrt(Dot(in, in));

    Scale(out, inverse, in);
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void Translate(Matrix *out, const Matrix *in, const Vec3 *offset)
{
    func_0EC9F8(out, 0, in, offset->x, offset->y, offset->z);
}

static inline void ScaleInPlace(Matrix *matrix, float scale)
{
    func_0ECE10(0, matrix, scale, scale, scale);
}

static inline void Follow(float *value, float *speed, float target, float damping, float rate)
{
    float offset = *value - target;
    float moved = (*speed + offset * rate) * damping;
    float next = moved + offset * damping;

    *value = next + target;
    *speed = moved - next * rate;
}

static inline void MoveSpring(Spring *spring, float damping)
{
    Follow(&spring->value, &spring->speed, spring->target, damping, (0.5f * STEP));
}

static inline void MoveTrail(Trail *trail, Matrix *matrix, Vec3 *point, const Vec3 *front)
{
    Copy(&trail->old_tail, &trail->tail);
    Copy(&trail->old_axis, &trail->axis);
    func_0EABF0(&trail->tail, matrix, point);
    Negate(&trail->axis, front);
}

static inline void Store(Record *record, const Vec3 *pos, const void *source, float radius, int kind)
{
    record->pos = *pos;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static inline void Project(const Vec3 *pos, float *across, float *along)
{
    *across = Dot(pos, &D_002F3D20.grid.axis_x);
    *along = Dot(pos, &D_002F3D20.grid.axis_y);
}

static inline void ToCell(float across, float along, int *x, int *y)
{
    *x = (int)((across - GRID_MIN_X) * 0.0833333358168602f);
    *y = (int)((along - GRID_MIN_Y) * 0.0833333358168602f);
}

static inline void AddToGrid(const Vec3 *pos, const void *source, float radius, int kind)
{
    float across;
    float along;
    int x;
    int y;
    Cell *cell;

    Project(pos, &across, &along);
    ToCell(across, along, &x, &y);
    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &D_002F3D20.grid.cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static inline Listener *Hero(void)
{
    return &D_00177D78;
}

static inline void UpdateSound(int sound, VoiceLink *link, Vec3 *pos, float amount)
{
    float volume = amount * D_0015D5C8[sound].volume;
    Voice *voice = link->voice;

    if (voice) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (volume < 0.015625f || DistanceSquared(&Hero()->pos, pos) >= group->range) {
            func_12B488(link, sound);
        } else {
            voice->pos = *pos;
            voice->volume = volume;
        }
    } else if (volume > 0.015625f) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (DistanceSquared(&Hero()->pos, pos) < group->range) {
            SoundInfo *info = &D_0015D5C8[sound];

            func_12B2C0(sound, group, pos, link, info->inner_range, info->outer_range, info->volume * volume, info->pitch);
        }
    }
}

static inline void Recoil(Turret *turret, Matrix *world)
{
    Vec3 arm;
    Vec3 direction;
    Vec3 axis;
    Matrix turn;
    Config *config = turret->config;

    if (func_0FF868(world, turret->mounts, D_002EFB80, D_002F0360, config->muzzles, &turret->matrix, &turret->model_matrix, turret->animation)) {
        func_0EB828(&arm, &turret->matrix, &world->pos, 0);
        func_0EB6D0(&direction, &turret->matrix, &world->front, 0);
        Cross(&axis, &arm, &direction);
        if (Normalize(&axis, &axis)) {
            NormalizeFast(&direction, &direction);
            func_0FD978(turret->recoil, &axis, &direction, config->recoil);
        }
    }
    func_0FD8B0(&turn, turret->recoil, 1.0f);
    func_0EC3A0(&turret->rotation, &turret->rotation, &turn);
}

static inline void AddPoints(Turret *turret, float scale)
{
    Vec3 points[6];
    int i;

    func_0EAD10(points, &turret->matrix, D_00170108, 6);
    for (i = 0; i < 6; i++)
        AddToGrid(&points[i], &turret->link, scale * D_00170150[i], 31);
}

static inline void DrawTrails(Group *group, int total)
{
    if (total > 0) {
        int count = total * 2;
        int out = func_13ECD8(count);

        if (out != 0) {
            Pool *pool;

            for (pool = group->pools; pool != 0; pool = pool->next) {
                Turret *turret;

                for (turret = pool->list->active; turret != 0; turret = turret->next) {
                    float stretch = turret->stretch.value;
                    Trail *trail = turret->trails;
                    Trail *end = trail + 2;

                    for (; trail != end; trail++) {
                        func_13EB68(trail, &D_0015CB28, stretch);
                        out = func_0D0728(out, trail, D_0015CB28.points, 2, &turret->matrix.right, &turret->matrix.up, &turret->matrix.front, &trail->tail, D_0015CB28.width + D_0015CB28.width_range * stretch);
                    }
                }
            }
            func_13ECF8(&D_0015CB28, count);
        }
    }
}

void func_10D968(Group *group)
{
    int total = 0;
    Pool *pool;

    for (pool = group->pools; pool != 0; pool = pool->next) {
        TurretList *list = pool->list;
        int count = pool->count;
        Turret **link = &list->active;
        Turret *turret = *link;

        while (turret != 0) {
            Turret *next = turret->next;

            turret->age -= 1.0f;
            if (turret->health <= 0.0f) {
                if (!turret->quiet) {
                    func_0F6E90(2, turret->number, &turret->matrix.pos, turret->scale * D_00170150[0]);
                    func_10D808(turret);
                }
                count--;
                func_10D670(turret);
                *link = next;
                turret->next = list->unused;
                list->unused = turret;
            } else {
                Matrix world;
                float model_scale;
                int i;
                unsigned int k;

                Call(turret, 4);
                func_0FCF38(&turret->rotation, turret->queue);
                Recoil(turret, &world);
                func_0FDA50(&world, turret->sway);
                func_0EC5C0(&turret->rotation, &turret->rotation, &world);
                func_0EC3A0(&world, &turret->rotation, &turret->basis);
                func_0ECD00(&turret->matrix, 0, &world, turret->scale, turret->scale, turret->scale);
                model_scale = D_002EFDE8.model_scale;
                Translate(&turret->model_matrix, &turret->matrix, &D_001700A8);
                ScaleInPlace(&turret->model_matrix, model_scale);
                if (turret->armed & 1 && !(turret->fade < 0.999999f)) {
                    Config *config = turret->config;

                    for (i = 0; i < 3; i++)
                        func_0FF0B0(&turret->mounts[i], &D_002EFB80[i], &D_002F0360[i], &config->muzzles[i], &turret->matrix, &turret->model_matrix, turret->animation);
                }
                MoveSpring(&turret->stretch, D_002EFA40);
                for (k = 0; k < 2; k++)
                    MoveTrail(&turret->trails[k], &turret->matrix, &D_001700C8[k], &world.front);
                AddPoints(turret, turret->scale);
                Call(turret, 6);
                UpdateSound(11, &turret->voice, &turret->matrix.pos, turret->stretch.value);
                turret->fade = Min(turret->fade + 0.239999995f, 1.0f);
                link = &turret->next;
            }
            turret = next;
        }
        pool->count = count;
        total += count;
    }
    func_13B630(D_002EFDE8.animations);
    DrawTrails(group, total);
}
