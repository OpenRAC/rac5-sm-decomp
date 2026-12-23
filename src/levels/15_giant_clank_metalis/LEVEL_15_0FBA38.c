/* RAC5 role
 * Symbol: func_0FBA38
 * Name: UpdateHomingShells
 * Kind: descriptive
 * Subsystem: Giant Clank / Projectiles
 * Confidence: medium
 * Behavior: Moves every shell of a launcher. A flying shell spins around its
 *   direction, moves forward, steers toward the target until the turn would
 *   become too sharp, and emits two kinds of smoke between its old and new
 *   tail. Contact with the target calls the hit routine and bursts the shell;
 *   contact with the ground plane or the end of its life runs the impact
 *   effects, and after a ground contact the shell stays as a blast whose reach
 *   changes with its age. Removed shells are replaced by the last one of the
 *   block. Live shells update their record in the light grid and their looping
 *   sound.
 * Evidence: The class table at LEVEL_15:0x16F730 holds this address next to
 *   the draw function LEVEL_15:0x0FC5B8 of the same 112-byte records.
 *   LEVEL_15:0x0FB7B8 is the accepted impact effect function,
 *   LEVEL_15:0x0FBA08 stops the sound of a record, and the code has the same
 *   shape as the accepted homing update LEVEL_15:0x11F580. The target is the
 *   position at D_002A8B58 plus 0x44050.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FBA38, LEVEL_21.REL + 0x0FBA38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FBA38 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    Vec3 end;
    Vec3 reverse;
} Tail;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 origin;
    float age;
    Tail tail;
    unsigned char active;
    unsigned char hidden;
    char pad4E[2];
    float cosine;
    float sine;
    void *style;
    float phase[2];
    VoiceLink voice;
} Particle;

typedef struct ParticlePool {
    struct ParticlePool *next;
    char pad04[8];
    Particle *particles;
    int count;
} ParticlePool;

typedef struct {
    int texture;
    unsigned int flags;
    float rate;
    char particle[0x3C];
} Smoke;

typedef struct {
    char pad00[4];
    float travel;
    float turn;
    char pad0C[0x10];
    float first_reach;
    float last_reach;
    char pad24[0x1C];
    char hit[0x20];
    Smoke smoke[2];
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
    float fade_step;
    void *emitters[2];
} Emitter;

typedef struct {
    Tail *previous;
    Tail *current;
    void *particle;
} Segment;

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
extern float floorf(float x);
extern float func_020E18(void);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, const Vec3 *direction, const Vec3 *old_up, const Vec3 *old_right);
extern void func_0FB7B8(Emitter *emitter, Particle *particle);
extern void func_0FBA08(Particle *particle);
extern void func_12B2A8(VoiceLink *link, VoiceLink *from);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_137228(Vec3 *pos, Vec3 *direction, void *hit);
extern void func_13E720(void *emitter, Segment *segment, int count, float offset, float step);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Dot3(float ax, float ay, float az, float bx, float by, float bz)
{
    return ax * bx + ay * by + az * bz;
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

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void FindCell(int *x, int *y, const Vec3 *pos, const Vec3 *axis_x, const Vec3 *axis_y)
{
    float across = Dot(pos, axis_x);
    float along = Dot(pos, axis_y);

    *x = (int)((across - GRID_MIN_X) * 0.0833333358168602f);
    *y = (int)((along - GRID_MIN_Y) * 0.0833333358168602f);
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
    int x;
    int y;
    Cell *cell;

    FindCell(&x, &y, pos, &D_002F3D98.axis_x, &D_002F3D98.axis_y);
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

static __inline__ void EmitSmoke(float rate, float time, float *phase, void *emitter, Segment *segment)
{
    float step;
    float old;
    float total;
    float count;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    old = *phase;
    total = old + rate * time;
    count = floorf(total);
    if (count > 0.0f) {
        func_13E720(emitter, segment, (int)count, (1.0f - old) * step, step);
        *phase = total - count;
    } else {
        *phase = total;
    }
}

static __inline__ void Hit(Particle *p, Settings *settings, float x, float y, float z)
{
    Vec3 spot;

    Set(&spot, x, y, z);
    func_137228(&spot, &p->direction, settings->hit);
}

static __inline__ int Blast(Particle *p, Settings *settings, float age, float targetX, float targetY, float targetZ)
{
    int over = 0;

    if (age < 0.0f) {
        over = 1;
    } else {
        float x = p->origin.x;
        float y = p->origin.y;
        float z = p->origin.z;
        float dx = targetX - x;
        float dy = targetY - y;
        float dz = targetZ - z;
        float reach = settings->last_reach + (settings->first_reach - settings->last_reach) * age + D_002A8B58.radius;

        if (dx * dx + dy * dy + dz * dz < reach * reach) {
            Hit(p, settings, x, y, z);
            over = 1;
        }
    }
    return over;
}

void func_0FBA38(Emitter *emitter)
{
    Settings *settings = emitter->settings;
    float step = emitter->step;
    float targetX = D_002A8B58.pos.x;
    float targetY = D_002A8B58.pos.y;
    float targetZ = D_002A8B58.pos.z;
    float reach = D_002A8B58.radius * D_002A8B58.radius;
    float scale = func_020E18();
    float length = emitter->length;
    float turn = settings->turn * scale;
    float travel = settings->travel * scale;
    float lightRadius = emitter->light_radius;
    float normalX = D_002F3D98.normal.x;
    float normalY = D_002F3D98.normal.y;
    float normalZ = D_002F3D98.normal.z;
    float ground = Dot3(targetX, targetY, targetZ, normalX, normalY, normalZ);
    float x;
    float y;
    float z;
    float height;
    float toX;
    float toY;
    float toZ;
    float distance;
    ParticlePool *pool;

    for (pool = emitter->pools; pool != 0; pool = pool->next) {
        Particle *p = pool->particles;
        Particle *end = p + pool->count;

        do {
            float age = p->age;

            if (p->hidden) {
                if (Blast(p, settings, age, targetX, targetY, targetZ)) {
                    func_0FBA08(p);
                    end--;
                    if (p != end) {
                        *p = *end;
                        func_12B2A8(&p->voice, &end->voice);
                    }
                } else {
                    p->age = age - emitter->fade_step;
                    p++;
                }
                continue;
            }
            if (!(age < 0.0f)) {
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

                p->age = age - step;
                Set(&p->right, cosine * oldX + sine * oldUpX, cosine * oldY + sine * oldUpY, cosine * oldZ + sine * oldUpZ);
                Set(&p->up, cosine * oldUpX - sine * oldX, cosine * oldUpY - sine * oldY, cosine * oldUpZ - sine * oldZ);
                x = p->origin.x + moveX;
                y = p->origin.y + moveY;
                z = p->origin.z + moveZ;
                height = x * normalX + y * normalY + z * normalZ - ground;
                if (height <= 0.0f) {
                    float slope = directionX * normalX + directionY * normalY + directionZ * normalZ;

                    if (__builtin_fabsf(slope) > 0.00048828125f) {
                        float back = -height / slope;

                        x += directionX * back;
                        y += directionY * back;
                        z += directionZ * back;
                    }
                    p->hidden = 1;
                    Set(&p->origin, x, y, z);
                    goto burst;
                }
                toX = targetX - x;
                toY = targetY - y;
                toZ = targetZ - z;
                Set(&p->origin, x, y, z);
                distance = toX * toX + toY * toY + toZ * toZ;
                if (distance < reach) {
                    Hit(p, settings, x, y, z);
                    goto burst;
                } else {
                    Segment segment;
                    Tail tail;
                    unsigned int i;

                    Set(&tail.end, x + directionX * length, y + directionY * length, z + directionZ * length);
                    Set(&tail.reverse, -directionX, -directionY, -directionZ);
                    segment.previous = &p->tail;
                    segment.current = &tail;
                    for (i = 0; i < 2; i++) {
                        segment.particle = settings->smoke[i].particle;
                        EmitSmoke(settings->smoke[i].rate, 1.0f, &p->phase[i], emitter->emitters[i], &segment);
                    }
                    p->tail = tail;
                    if (p->active) {
                        float k = turn / Sqrt(distance);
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

                            if (newX * pullX + newY * pullY + newZ * pullZ < -0.00048828125f) {
                                p->active = 0;
                            } else {
                                Vec3 direction;

                                Set(&direction, newX, newY, newZ);
                                func_0EB9C8(&p->right, &p->up, &direction, &p->up, &p->right);
                                Copy(&p->direction, &direction);
                            }
                        }
                    }
                    AddToGrid(&p->origin, &p->style, lightRadius, 23);
                    UpdateSound(40, &p->origin, &p->voice);
                    p++;
                    continue;
                }
            }
        burst:
            func_0FB7B8(emitter, p);
            if (p->hidden) {
                p->age = 1.0f;
                func_12B488(&p->voice, 40);
                continue;
            }
            func_0FBA08(p);
            end--;
            if (p != end) {
                *p = *end;
                func_12B2A8(&p->voice, &end->voice);
            }
        } while (p != end);
        pool->count = end - pool->particles;
    }
}
