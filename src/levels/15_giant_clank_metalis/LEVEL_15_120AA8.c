/* RAC5 role
 * Symbol: func_120AA8
 * Name: UpdateSeekingParticles
 * Kind: descriptive
 * Subsystem: Weapons / Giant Clank projectiles
 * Confidence: medium
 * Behavior: Moves every particle of an emitter. Each one flies along its
 *   direction while it spins around that line on two turning rings. Every step
 *   it looks for the nearest target near the point it last aimed at, is pulled
 *   toward it, and turns to its new course. It then redraws its trail. A
 *   particle that touches something or whose time has run out bursts, plays a
 *   sound when the listener is near, damages what is around it and is replaced
 *   by the last particle.
 * Evidence: The record and the emitter are laid out as in the homing
 *   particles of LEVEL_15_11F580. func_133420 returns the nearest item near a
 *   point, func_1339B8 is the contact query, func_115BF8 updates the trail,
 *   func_114BB0 starts the burst and func_133AC8 notifies every object within
 *   the blast range. The meaning of the settings is inferred from how they are
 *   used.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x120AA8, LEVEL_21.REL + 0x120AA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x120AA8 */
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

typedef struct Effect Effect;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 origin;
    Vec3 start;
    float age;
    Vec3 target;
    Vec3 end;
    Effect *trail;
    float cosine;
    float sine;
    float radius;
    Ring rings[2];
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
    float pull;
    char pad0C[0xC];
    float seek_range;
    char pad1C[4];
    float blast_range;
    char pad24[0x28];
    int trail;
    int burst;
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
    float hit_radius;
} Emitter;

typedef struct {
    Vec3 pos;
    char pad0C[4];
    unsigned int flags;
    char pad14[4];
} Target;

typedef struct Contact Contact;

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

extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];

extern float sqrtf(float x);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, const Vec3 *direction, const Vec3 *old_up, const Vec3 *old_right);
extern void func_114BB0(unsigned int index, Vec3 *pos);
extern Effect *func_115BF8(unsigned int index, const Vec3 *from, const Vec3 *to, const void *axes, Effect *effect);
extern void func_120A80(Particle *p);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, void **out, float inner_range, float outer_range, float volume, float pitch);
extern Target *func_133420(Vec3 *pos, float range, unsigned int mask, unsigned int want);
extern Contact *func_1339B8(float *range, Vec3 *point, Vec3 *normal, Vec3 *center, float radius, int filter, int flags);
extern void func_133AC8(const Vec3 *point, int argument, int filter, int flags, float range);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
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

static __inline__ void Play(int sound, SoundGroup *group, Vec3 *pos, void **voice)
{
    SoundInfo *info = &D_0015D5C8[sound];

    func_12B2C0(sound, group, pos, voice, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static __inline__ void PlayNear(int sound, Vec3 *pos, void **voice)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];

    if (DistanceSquared(&listener->pos, pos) > group->range)
        return;
    Play(sound, group, pos, voice);
}

void func_120AA8(Emitter *emitter)
{
    Settings *settings = emitter->settings;
    float step = emitter->step;
    float length = emitter->length;
    float pull = settings->pull;
    float travel = settings->travel;
    float hitRadius = emitter->hit_radius;
    float seekRange = settings->seek_range;
    int trail = settings->trail;
    int burst = settings->burst;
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
                float rightX = cosine * oldX + sine * oldUpX;
                float rightY = cosine * oldY + sine * oldUpY;
                float rightZ = cosine * oldZ + sine * oldUpZ;
                float upX = cosine * oldUpX - sine * oldX;
                float upY = cosine * oldUpY - sine * oldY;
                float upZ = cosine * oldUpZ - sine * oldZ;
                float sumX = 0.0f;
                float sumY = 0.0f;
                float side;
                float moveX;
                float moveY;
                float moveZ;
                float velocityX;
                float velocityY;
                float velocityZ;
                float square;
                float x;
                float y;
                float z;
                float tipX;
                float tipY;
                float tipZ;
                float range;
                Target *target;
                Vec3 spot;
                Vec3 point;
                Vec3 normal;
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
                side = p->radius + sumX;
                moveX = side * rightX + sumY * upX;
                moveY = side * rightY + sumY * upY;
                moveZ = side * rightZ + sumY * upZ;
                target = func_133420(&p->target, seekRange, 0xC, 0xC);
                if (target != 0) {
                    float targetX = target->pos.x;
                    float targetY = target->pos.y;
                    float targetZ = target->pos.z;
                    float toX;
                    float toY;
                    float toZ;
                    float k;

                    Set(&p->target, targetX, targetY, targetZ);
                    toX = targetX - p->start.x;
                    toY = targetY - p->start.y;
                    toZ = targetZ - p->start.z;
                    k = pull / Sqrt(toX * toX + toY * toY + toZ * toZ);
                    moveX += toX * k;
                    moveY += toY * k;
                    moveZ += toZ * k;
                } else {
                    Copy(&p->target, &p->origin);
                }
                velocityX = p->direction.x * travel + moveX;
                velocityY = p->direction.y * travel + moveY;
                velocityZ = p->direction.z * travel + moveZ;
                square = velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ;
                if (square > 0.0001f) {
                    float inverse = 1.0f / Sqrt(square);

                    Set(&spot, velocityX * inverse, velocityY * inverse, velocityZ * inverse);
                    func_0EB9C8(&p->right, &p->up, &spot, &p->up, &p->right);
                    Copy(&p->direction, &spot);
                    velocityX = p->direction.x * travel;
                    velocityY = p->direction.y * travel;
                    velocityZ = p->direction.z * travel;
                }
                x = p->start.x + velocityX;
                y = p->start.y + velocityY;
                z = p->start.z + velocityZ;
                tipX = x + p->direction.x * length;
                tipY = y + p->direction.y * length;
                tipZ = z + p->direction.z * length;
                Set(&spot, tipX, tipY, tipZ);
                p->trail = func_115BF8(trail, &p->end, &spot, p, p->trail);
                Set(&p->start, x, y, z);
                Set(&p->origin, x, y, z);
                Set(&p->end, tipX, tipY, tipZ);
                if (func_1339B8(&range, &point, &normal, &p->start, hitRadius, 2, 2) == 0) {
                    p++;
                    continue;
                }
                Copy(&p->origin, &point);
            }
            p->trail = func_115BF8(trail, &p->end, &p->origin, p, p->trail);
            func_114BB0(burst, &p->origin);
            PlayNear(5, &p->origin, 0);
            end--;
            func_133AC8(&p->origin, (int)settings->hit, 0x10, 0x10, settings->blast_range);
            func_120A80(p);
            if (p != end)
                *p = *end;
        } while (p != end);
        pool->count = end - pool->particles;
    }
}
