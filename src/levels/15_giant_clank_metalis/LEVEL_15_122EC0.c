/* RAC5 role
 * Symbol: func_122EC0
 * Name: GCSPAR_EnemyBoltUpdateOnly
 * Kind: descriptive
 * Subsystem: Giant Clank / Projectiles
 * Confidence: high
 * Behavior: Advances every enemy bolt of a particle group for one frame. An
 *   expired bolt is replaced by the last one of its block. A bolt that enters
 *   the sphere of the player's ship is traced against it, throws sparks,
 *   damages the ship, stores its hit time and plays sound 0x20. The bolts that
 *   pass within 20 units add to a loudness, which drives one looping sound
 *   0x1D at the ship, or stops it when the loudness is too low.
 * Evidence: func_0DEAE0 intersects a ray with a sphere, here with the centre
 *   D_002ECBA8 and the radius kept in D_002A8B58. func_137228 receives the
 *   contact, the motion and the hit record of the bolt settings, func_115318
 *   emits the splash, and func_12B2C0 and func_12B488 start and stop a sound.
 *   The similar function in OpenRAC/rac-sac-decomp is named
 *   GCSPAR_EnemyBoltUpdateOnly.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x122EC0, LEVEL_21.REL + 0x122EC0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x122EC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int unk_00;
} HitInfo;

typedef struct {
    char pad00[0xC];
    float reach;
    char pad10[0x18];
    HitInfo hit;
    char pad2C[4];
    float decay;
    char pad34[0x28];
    float length;
} BoltSettings;

typedef struct {
    float life;
    float hit;
    Vec3 pos;
    Vec3 velocity;
    const BoltSettings *settings;
} Bolt;

typedef struct BoltGroup {
    struct BoltGroup *previous;
    struct BoltGroup *next;
    Bolt *bolts;
    unsigned short first;
    unsigned short count;
} BoltGroup;

typedef struct {
    char pad00[0x14];
    float volume;
    char pad18[0xC];
    Vec3 pos;
} Voice;

typedef struct {
    Voice *voice;
    void *next;
    void *prev;
} VoiceLink;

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

typedef struct {
    char pad00[0x44050];
    Vec3 pos;
    float radius;
} World;

enum {
    SOUND_BOLT_NEAR = 0x1D,
    SOUND_BOLT_HIT = 0x20
};

extern SoundInfo D_0015D5C8[];
extern const Vec3 D_0016C5D8;
extern Listener D_00177D78;
extern World D_002A8B58;
extern Vec3 D_002ECBA8;
extern VoiceLink D_002F2CFC;
extern SoundGroup D_002F2FE0[];

extern float sqrtf(float x);
extern int func_0DEAE0(float *time, const Vec3 *start, const Vec3 *motion, const Vec3 *center, float max_time, float radius_squared);
extern void func_115318(int id, const Vec3 *pos, const Vec3 *velocity, const Vec3 *normal);
extern void *func_12B2C0(int sound, SoundGroup *group, const Vec3 *pos, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_137228(const Vec3 *pos, const Vec3 *direction, const HitInfo *hit);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* Limits a value to the range from zero to half of twice_max, and halves it. */
static __inline__ float HalfClamp(float value, float twice_max)
{
    float twice = value + __builtin_fabsf(value);

    return (twice + twice_max - __builtin_fabsf(twice_max - twice)) * 0.25f;
}

static __inline__ unsigned char IsPlaying(const VoiceLink *link)
{
    return link->voice != 0;
}

static __inline__ void Play(int sound, SoundGroup *group, const Vec3 *pos, VoiceLink *link, float scale)
{
    SoundInfo *info = &D_0015D5C8[sound];

    func_12B2C0(sound, group, pos, link, info->inner_range, info->outer_range, info->volume * scale, info->pitch);
}

static __inline__ void PlayNear(int sound, const Vec3 *pos, VoiceLink *link, float scale)
{
    Listener *listener;
    SoundGroup *group;

    if (link != 0 && link->voice != 0)
        func_12B488(link, sound);
    listener = &D_00177D78;
    group = &D_002F2FE0[sound];
    if (DistanceSquared(&listener->pos, pos) > group->range)
        return;
    Play(sound, group, pos, link, scale);
}

static __inline__ void UpdateSound(int sound, const Vec3 *pos, VoiceLink *link)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    float distance = DistanceSquared(&listener->pos, pos);

    if (link->voice != 0) {
        link->voice->pos = *pos;
        if (distance >= group->range)
            func_12B488(link, sound);
    } else if (distance < group->range) {
        Play(sound, group, pos, link, 1.0f);
    }
}

static __inline__ void ScaleVolume(int sound, VoiceLink *link, float scale)
{
    if (link->voice != 0)
        link->voice->volume = D_0015D5C8[sound].volume * scale;
}

void func_122EC0(BoltGroup *group)
{
    float loudness = 0.0f;
    float shipX = D_002A8B58.pos.x;
    float shipY = D_002A8B58.pos.y;
    float shipZ = D_002A8B58.pos.z;
    float radiusSquared = D_002A8B58.radius * D_002A8B58.radius;
    BoltGroup *block;

    for (block = group->next; block != group; block = block->next) {
        Bolt *bolt = block->bolts + block->first;
        Bolt *end = bolt + block->count;

        do {
            const BoltSettings *settings = bolt->settings;
            float life = bolt->life - settings->decay;

            if (life <= 0.0f) {
                *bolt = *--end;
                continue;
            }
            if (bolt->hit == 0.0f) {
                float stepX = bolt->velocity.x * life;
                float stepY = bolt->velocity.y * life;
                float stepZ = bolt->velocity.z * life;
                float dx = shipX - (bolt->pos.x + stepX);
                float dy = shipY - (bolt->pos.y + stepY);
                float dz = shipZ - (bolt->pos.z + stepZ);
                float distance = dx * dx + dy * dy + dz * dz;

                if (distance < radiusSquared) {
                    Vec3 start;
                    Vec3 motion;
                    Vec3 spot;
                    Vec3 normal;
                    float time;
                    float hit;

                    Add(&start, &bolt->pos, &bolt->velocity);
                    Scale(&motion, &bolt->velocity, -settings->length);
                    func_0DEAE0(&time, &start, &motion, &D_002ECBA8, settings->reach, radiusSquared);
                    AddScaled(&spot, &start, &motion, time);
                    hit = 1.0f - time * settings->length;
                    Set(&normal, -motion.x, -motion.y, -motion.z);
                    func_115318(2, &spot, &D_0016C5D8, &normal);
                    func_137228(&spot, &motion, &bolt->settings->hit);
                    bolt->hit = hit;
                    PlayNear(SOUND_BOLT_HIT, &spot, 0, 1.0f);
                    continue;
                }
                if (distance < 400.0f)
                    loudness += HalfClamp(20.0f - Sqrt(distance), 26.0f);
            }
            bolt->life = life;
            bolt++;
        } while (bolt != end);
        block->count = end - (block->bolts + block->first);
    }

    loudness *= 1.0f / 65.0f;
    if (loudness > 0.02f) {
        float limit = 1.0f;

        loudness = *Min(&loudness, &limit);
        if (!IsPlaying(&D_002F2CFC))
            PlayNear(SOUND_BOLT_NEAR, &D_002ECBA8, &D_002F2CFC, loudness);
        else
            UpdateSound(SOUND_BOLT_NEAR, &D_002ECBA8, &D_002F2CFC);
        ScaleVolume(SOUND_BOLT_NEAR, &D_002F2CFC, loudness);
    } else {
        func_12B488(&D_002F2CFC, SOUND_BOLT_NEAR);
    }
}
