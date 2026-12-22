/* RAC5 role
 * Symbol: func_11F580
 * Name: UpdateHomingParticles
 * Kind: descriptive
 * Subsystem: Weapons / Giant Clank projectiles
 * Confidence: medium
 * Behavior: Moves every particle of an emitter. Each one flies along its
 *   direction, spins around that line on two turning rings and steers toward
 *   the player until the turn becomes too sharp or it has stayed low for too
 *   long. Contact with the player calls the hit routine and bursts the
 *   particle. One whose life has run out also bursts, and one behind the
 *   ground plane is dropped. A removed particle is replaced by the last one.
 *   Live ones update their trail, light record and looping sound.
 * Evidence: func_115BF8 updates the trail, func_137228 takes the hit data,
 *   func_114BB0 and a second sound start the burst, and func_12B2C0 and
 *   func_12B488 start and stop sounds by listener distance. The records go
 *   into the same grid as those of LEVEL_15_131CB0. The spawner is
 *   LEVEL_15_120490. Homing on the player is inferred from the position at
 *   D_002A8B58 plus 0x44050.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11F580, LEVEL_21.REL + 0x11F580; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11F580 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Ring;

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
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 origin;
    Vec3 start;
    float age;
    Vec3 end;
    int state;
    unsigned char active;
    char pad51[3];
    float cosine;
    float sine;
    float speed;
    float size;
    Ring rings[2];
    void *style;
    VoiceLink voice;
} Particle;

typedef struct ParticlePool {
    struct ParticlePool *next;
    char pad04[8];
    Particle *particles;
    int count;
} ParticlePool;

typedef struct {
    char pad00[4];
    float travel;
    float turn;
    char pad0C[0x48];
    float ground_range;
    char pad58[8];
    int trail;
    int burst;
    int sound;
    int burst_sound;
    char hit[4];
} Settings;

typedef struct {
    char pad00[8];
    ParticlePool *pools;
    char pad0C[0x2C];
    Settings *settings;
    float step;
    char pad40[4];
    float length;
    char pad48[4];
    float light_radius;
    float turn_scale;
    float turn_base;
    float turn_range;
    float ground_limit;
} Emitter;

typedef struct {
    char pad00[0x44050];
    Vec3 pos;
    float radius;
} World;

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

extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;
extern World D_002A8B58;
extern SoundGroup D_002F2FE0[];
extern Grid D_002F3D98;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_020E18(void);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, const Vec3 *direction, const Vec3 *old_up, const Vec3 *old_right);
extern void func_114BB0(unsigned int index, Vec3 *pos);
extern int func_115BF8(unsigned int index, Vec3 *from, Vec3 *to, void *matrix, int handle);
extern void func_11F530(Particle *p, Settings *settings);
extern void func_12B2A8(VoiceLink *link, VoiceLink *from);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_137228(Vec3 *pos, Vec3 *direction, void *hit);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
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
    x = (int)((across - GRID_MIN_X) * 0.0833333358168602f);
    y = (int)((along - GRID_MIN_Y) * 0.0833333358168602f);
    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &D_002F3D98.cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static __inline__ void Play(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *link)
{
    SoundInfo *info = &D_0015D5C8[sound];

    func_12B2C0(sound, group, pos, link, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static __inline__ void PlayNear(int sound, Vec3 *pos, VoiceLink *link)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];

    if (DistanceSquared(&listener->pos, pos) > group->range)
        return;
    Play(sound, group, pos, link);
}

static __inline__ void UpdateSound(int sound, Vec3 *pos, VoiceLink *link)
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

void func_11F580(Emitter *emitter)
{
    Settings *settings = emitter->settings;
    float step = emitter->step;
    float playerX = D_002A8B58.pos.x;
    float playerY = D_002A8B58.pos.y;
    float playerZ = D_002A8B58.pos.z;
    float reach = D_002A8B58.radius * D_002A8B58.radius;
    float scale = func_020E18();
    float length = emitter->length;
    float turn = settings->turn * scale;
    float travel = settings->travel * scale;
    float lightRadius = emitter->light_radius;
    float turnScale = emitter->turn_scale;
    float turnBase = emitter->turn_base;
    float turnRange = emitter->turn_range;
    float groundRange = settings->ground_range;
    float groundLimit = emitter->ground_limit;
    int trail = settings->trail;
    int burst = settings->burst;
    float normalX = D_002F3D98.normal.x;
    float normalY = D_002F3D98.normal.y;
    float normalZ = D_002F3D98.normal.z;
    float pointX = D_002F3D98.point.x;
    float pointY = D_002F3D98.point.y;
    float pointZ = D_002F3D98.point.z;
    float ground = pointX * normalX + pointY * normalY + pointZ * normalZ;
    ParticlePool *pool;

    for (pool = emitter->pools; pool != 0; pool = pool->next) {
        Particle *p = pool->particles;
        Particle *end = p + pool->count;

        do {
            if (!(p->age < 0.0f)) {
                float sine = p->sine;
                float cosine = p->cosine;
                float oldX = p->right.x;
                float oldY = p->right.y;
                float oldZ = p->right.z;
                float oldUpX = p->up.x;
                float oldUpY = p->up.y;
                float oldUpZ = p->up.z;
                float directionX = p->direction.x;
                float directionY = p->direction.y;
                float directionZ = p->direction.z;
                float moveX = directionX * travel;
                float moveY = directionY * travel;
                float moveZ = directionZ * travel;
                float rightX = cosine * oldX + sine * oldUpX;
                float rightY = cosine * oldY + sine * oldUpY;
                float rightZ = cosine * oldZ + sine * oldUpZ;
                float upX = cosine * oldUpX - sine * oldX;
                float upY = cosine * oldUpY - sine * oldY;
                float upZ = cosine * oldUpZ - sine * oldZ;
                float sumX = 0.0f;
                float sumY = 0.0f;
                float side;
                float startX;
                float startY;
                float startZ;
                float x;
                float y;
                float z;
                float height;
                float toX;
                float toY;
                float toZ;
                float distance;
                float tipX;
                float tipY;
                float tipZ;
                Vec3 tip;
                Vec3 spot;
                unsigned int i;

                p->age -= step;
                Set(&p->right, rightX, rightY, rightZ);
                Set(&p->up, upX, upY, upZ);
                for (i = 0; i < 2; i++) {
                    float s = p->rings[i].sine;
                    float c = p->rings[i].cosine;
                    float ringX = p->rings[i].x;
                    float ringY = p->rings[i].y;
                    float turnedX = c * ringX - s * ringY;
                    float turnedY = c * ringY + s * ringX;

                    p->rings[i].x = turnedX;
                    p->rings[i].y = turnedY;
                    sumX += turnedX;
                    sumY += turnedY;
                }
                side = p->speed + sumX;
                startX = p->start.x + moveX;
                startY = p->start.y + moveY;
                startZ = p->start.z + moveZ;
                x = startX + side * rightX + sumY * upX;
                y = startY + side * rightY + sumY * upY;
                z = startZ + side * rightZ + sumY * upZ;
                height = x * normalX + y * normalY + z * normalZ - ground;
                if (height < 0.0f)
                    goto remove;
                if (height < groundRange) {
                    float awayX = x - pointX;
                    float awayY = y - pointY;
                    float awayZ = z - pointZ;
                    float dx = awayX - height * normalX;
                    float dy = awayY - height * normalY;
                    float dz = awayZ - height * normalZ;

                    if (dx * dx + dy * dy + dz * dz > groundLimit) {
                        p->size -= 1.0f;
                        if (p->size < 0.0f)
                            p->active = 0;
                    }
                }
                toX = playerX - x;
                toY = playerY - y;
                toZ = playerZ - z;
                tipX = x + directionX * length;
                tipY = y + directionY * length;
                tipZ = z + directionZ * length;
                Set(&tip, tipX, tipY, tipZ);
                p->state = func_115BF8(trail, &p->end, &tip, p, p->state);
                Set(&p->start, startX, startY, startZ);
                Set(&p->end, tipX, tipY, tipZ);
                Set(&p->origin, x, y, z);
                distance = toX * toX + toY * toY + toZ * toZ;
                if (distance < reach) {
                    Set(&spot, x, y, z);
                    func_137228(&spot, &p->direction, settings->hit);
                    goto burst;
                }
                if (p->active) {
                    float range = Sqrt(distance);
                    float k = turn / range;
                    float pullX = toX * k;
                    float pullY = toY * k;
                    float pullZ = toZ * k;
                    float nextX = moveX + pullX;
                    float nextY = moveY + pullY;
                    float nextZ = moveZ + pullZ;
                    float square = nextX * nextX + nextY * nextY + nextZ * nextZ;

                    if (square > 0.0001f) {
                        float inverse = 1.0f / Sqrt(square);
                        float newX = nextX * inverse;
                        float newY = nextY * inverse;
                        float newZ = nextZ * inverse;

                        if (newX * pullX + newY * pullY + newZ * pullZ < turnBase + turnRange * Min(range * turnScale, 1.0f)) {
                            p->active = 0;
                        } else {
                            Set(&spot, newX, newY, newZ);
                            func_0EB9C8(&p->right, &p->up, &spot, &p->up, &p->right);
                            Copy(&p->direction, &spot);
                        }
                    }
                }
                AddToGrid(&p->origin, &p->style, lightRadius, 23);
                UpdateSound(settings->sound, &p->origin, &p->voice);
                p++;
                continue;
            }
        burst:
            p->state = func_115BF8(trail, &p->end, &p->origin, p, p->state);
            func_114BB0(burst, &p->origin);
            PlayNear(settings->burst_sound, &p->origin, 0);
        remove:
            func_11F530(p, settings);
            end--;
            if (p != end) {
                *p = *end;
                func_12B2A8(&p->voice, &end->voice);
            }
        } while (p != end);
        pool->count = end - pool->particles;
    }
}
