/* RAC5 role
 * Symbol: func_110F50
 * Name: UpdateHomingShots
 * Kind: descriptive
 * Subsystem: Weapons / Shots
 * Confidence: medium
 * Behavior: Per-frame update of all live shots of a pool. For each shot it
 *   runs the hooks of its state, builds its transform, records it in the
 *   contact grid, eases its glow, shifts its trail and updates its sound by
 *   distance and volume. A shot whose life has ended bursts unless it was
 *   removed silently, and goes back to the free list. At the end the trails of
 *   all remaining shots are drawn with one draw buffer.
 * Evidence: The pool, state table D_00170328 and offsets are the ones the
 *   creator LEVEL_15:111B38 fills; func_110E90 leaves the state and stops the
 *   voice; func_12B2C0 and func_12B488 start and stop sound 9; func_13ECD8 and
 *   func_13ECF8 open and close the draw buffer that func_0D0728 fills. Which
 *   weapon the pool belongs to is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x112240
 */

/* LEVEL_15.REL:0x112240 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x14];
    float volume;
    char pad18[0xC];
    Vec3 position;
} Voice;

typedef struct {
    float value;
    float speed;
    float goal;
} Follower;

typedef struct {
    char link[0x30];
    Vec3 previousPoint;
    Vec3 previousDirection;
    Vec3 point;
    Vec3 direction;
    char pad60[8];
} Trail;

typedef struct Shot Shot;

struct Shot {
    Shot *next;
    int state;
    char pad08[0x74];
    Transform basis;
    Transform rotation;
    Transform transform;
    unsigned char flags;
    unsigned char reset;
    short type;
    char queue[0x134];
    float scale;
    float age;
    float life;
    char pad250[8];
    void *callbacks;
    Trail trail;
    Follower glow;
    Voice *voice;
};

typedef struct {
    Shot *first;
    Shot *free;
} ShotList;

typedef struct ShotBlock {
    struct ShotBlock *next;
    char pad04[8];
    ShotList *list;
    int count;
} ShotBlock;

typedef struct {
    char pad00[8];
    ShotBlock *blocks;
} ShotPool;

typedef struct {
    void (*init)(Shot *shot);
    void (*exit)(Shot *shot);
    void (*enter)(Shot *shot);
    void (*leave)(Shot *shot);
    void (*move)(Shot *shot);
    void (*act)(Shot *shot);
    void (*finish)(Shot *shot);
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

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
    Vec3 point;
    char pad30[0xC8];
    Cell *cells;
} Grid;

typedef struct {
    char pad00[0x10];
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
    char pad00[0x118];
} Burst;

typedef struct {
    char pad00[0xC8];
    Burst *bursts;
    int count;
} BurstSet;

typedef struct {
    char pad00[8];
    float width;
    float width_scale;
    char texture[4];
} TrailStyle;

#define GRID_MIN_X -96.0f
#define GRID_MIN_Y -48.0f

extern TrailStyle D_0015CF90;
extern SoundInfo D_0015D5C8[];
extern Vec3 D_00170318;
extern StateSet D_00170328;
extern Listener D_00177D78;
extern const float D_002F0A60;
extern BurstSet D_002F0A84;
extern SoundGroup D_002F2FE0[];
extern Grid D_002F3D98;

extern int func_0D0728(int cursor, Trail *trail, void *texture, int count, Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *point,
                       float width);
extern void func_0EABF0(Vec3 *out, const Transform *transform, const Vec3 *in);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);
extern void func_0ECD00(Transform *out, void *unused, const Transform *in, float x, float y, float z);
extern void func_0F6E90(int event, int type, Vec3 *position, float radius);
extern void func_0FCF38(Transform *out, const void *queue);
extern void func_110E90(Shot *shot);
extern void func_114BB0(unsigned int index, Vec3 *position);
extern void *func_11D5D0(Burst *burst, Transform *transform, float scale, int kind);
extern Voice *func_12B2C0(int sound, SoundGroup *group, Vec3 *position, Voice **out, float inner_range, float outer_range,
                          float volume, float pitch);
extern void func_12B488(Voice **voice, int sound);
extern void func_13EB68(Trail *trail, TrailStyle *style, float glow);
extern int func_13ECD8(int count);
extern void func_13ECF8(TrailStyle *style, int count);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Project(float *x, float *y, const Vec3 *pos, const Vec3 *axis_x, const Vec3 *axis_y)
{
    *x = Dot(pos, axis_x);
    *y = Dot(pos, axis_y);
}

static __inline__ void Store(Record *record, const Vec3 *pos, void *source, float radius, int kind)
{
    record->pos = *pos;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static __inline__ void AddToGrid(const Vec3 *pos, void *source, float radius, int kind)
{
    float across;
    float along;
    int x;
    int y;
    Cell *cell;

    Project(&across, &along, pos, &D_002F3D98.axis_x, &D_002F3D98.axis_y);
    across -= GRID_MIN_X;
    along -= GRID_MIN_Y;
    x = (int)(across * 0.0833333358168602f);
    y = (int)(along * 0.0833333358168602f);
    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &D_002F3D98.cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static __inline__ Listener *Hero(void)
{
    return &D_00177D78;
}

static __inline__ void PlayNear(int sound, Vec3 *pos, Voice **voice)
{
    SoundGroup *group = &D_002F2FE0[sound];
    SoundInfo *info;

    if (DistanceSquared(&Hero()->pos, pos) > group->range)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, pos, voice, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static __inline__ void UpdateSound(int sound, Vec3 *pos, Voice **voice, float level)
{
    float volume = level * D_0015D5C8[sound].volume;
    Voice *current = *voice;

    if (current != 0) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (volume < 0.015625f || DistanceSquared(&Hero()->pos, pos) >= group->range) {
            func_12B488(voice, sound);
        } else {
            current->position = *pos;
            current->volume = volume;
        }
    } else if (volume > 0.015625f) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (DistanceSquared(&Hero()->pos, pos) < group->range) {
            SoundInfo *info = &D_0015D5C8[sound];

            func_12B2C0(sound, group, pos, voice, info->inner_range, info->outer_range, info->volume * volume,
                        info->pitch);
        }
    }
}

static __inline__ void Follow(float *value, float *speed, float goal, float rate, float decay)
{
    float offset = *value - goal;
    float pull = (*speed + offset * rate) * decay;
    float next = pull + offset * decay;

    *speed = pull - next * rate;
    *value = next + goal;
}

static __inline__ void StartBursts(BurstSet *set, Transform *transform, float scale)
{
    Burst *burst = set->bursts;
    Burst *end = burst + set->count;

    for (; burst != end; burst++)
        func_11D5D0(burst, transform, scale, -1);
}

static __inline__ void UpdateTransform(Shot *shot, Transform *world)
{
    func_0EC3A0(world, &shot->rotation, &shot->basis);
    func_0ECD00(&shot->transform, 0, world, shot->scale, shot->scale, shot->scale);
}

static __inline__ void Move(Shot *shot)
{
    State *state = &D_00170328.states[shot->state];

    if (state->move != 0)
        state->move(shot);
}

static __inline__ void Act(Shot *shot)
{
    State *state = &D_00170328.states[shot->state];

    if (state->act != 0)
        state->act(shot);
}

static __inline__ void Finish(Shot *shot)
{
    State *state = &D_00170328.states[shot->state];

    if (state->finish != 0)
        state->finish(shot);
}

static __inline__ void MoveTrail(Trail *trail, const Transform *transform, const Vec3 *offset, const Vec3 *direction)
{
    Copy(&trail->previousPoint, &trail->point);
    Copy(&trail->previousDirection, &trail->direction);
    func_0EABF0(&trail->point, transform, offset);
    Negate(&trail->direction, direction);
}

void func_110F50(ShotPool *pool)
{
    Transform world;
    ShotBlock *block;
    int total = 0;

    for (block = pool->blocks; block != 0; block = block->next) {
        ShotList *list = block->list;
        Shot **link = &list->first;
        Shot *shot = list->first;
        int count = block->count;

        while (shot != 0) {
            Shot *next;
            float scale;
            float radius;

            shot->age -= 1.0f;
            next = shot->next;
            Move(shot);
            func_0FCF38(&shot->rotation, shot->queue);
            scale = shot->scale;
            UpdateTransform(shot, &world);
            radius = scale * 1.5f;
            if (shot->life <= 0.0f) {
                if (shot->flags & 1)
                    goto remove;
                goto burst;
            }
            Act(shot);
            AddToGrid(&shot->transform.position, &shot->callbacks, radius, 31);
            Finish(shot);
            Follow(&shot->glow.value, &shot->glow.speed, shot->glow.goal, (0.5f * STEP), D_002F0A60);
            MoveTrail(&shot->trail, &shot->transform, &D_00170318, &world.axis[2]);
            UpdateSound(9, &shot->transform.position, &shot->voice, shot->glow.value);
            link = &shot->next;
            goto done;
        burst:
            func_0F6E90((shot->flags & 2) ? 6 : 1, shot->type, &shot->transform.position, radius);
            func_114BB0(0, &shot->transform.position);
            StartBursts(&D_002F0A84, &world, scale);
            PlayNear(10, &shot->transform.position, 0);
        remove:
            func_110E90(shot);
            count--;
            *link = next;
            shot->next = list->free;
            list->free = shot;
        done:
            shot = next;
        }
        block->count = count;
        total += count;
    }
    if (total > 0) {
        int cursor = func_13ECD8(total);

        if (cursor != 0) {
            ShotBlock *current;

            for (current = pool->blocks; current != 0; current = current->next) {
                Shot *shot;

                for (shot = current->list->first; shot != 0; shot = shot->next) {
                    func_13EB68(&shot->trail, &D_0015CF90, shot->glow.value);
                    cursor = func_0D0728(cursor, &shot->trail, D_0015CF90.texture, 2, &shot->transform.axis[0],
                                         &shot->transform.axis[1], &shot->transform.axis[2], &shot->trail.point,
                                         D_0015CF90.width + D_0015CF90.width_scale * shot->glow.value);
                }
            }
            func_13ECF8(&D_0015CF90, total);
        }
    }
}
