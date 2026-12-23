/* RAC5 role
 * Symbol: func_121D40
 * Name: UpdateFallingDebris
 * Kind: descriptive
 * Subsystem: Giant Clank / Debris
 * Confidence: medium
 * Behavior: Per-frame update of the free-flying pieces of Giant Clank
 *   levels. It moves every piece, removes those whose life ran out, and breaks
 *   those that come within a radius of one center: sparks, a sound, a hit
 *   effect and removal. It then keeps one looping sound alive whose volume
 *   grows with the number of pieces nearer than 20 units, and draws each
 *   remaining piece as one jittered particle of random size and color.
 * Evidence: The center and radius lie at 0x44050 of D_002A8B58, func_115318
 *   and func_137228 are the impact effects, func_12B2C0 and func_12B488 start
 *   and stop positional sounds, and func_07B5A8 reserves particles as in the
 *   accepted emitters. That the center is the player giant is inferred, and
 *   the name debris comes from the behavior only.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x121D40, LEVEL_21.REL + 0x121D40; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x121D40 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x10];
    char hit[4];
} DebrisType;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    float size;
    DebrisType *type;
} Debris;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Debris *items;
    unsigned short first;
    unsigned short count;
} Batch;

typedef struct {
    Vec3 position;
    unsigned int color;
    unsigned int size;
} Particle;

typedef struct {
    char pad_00000[0x44050];
    Vec3 center;
    float radius;
} World;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad_00[8];
    float pitch;
    float inner_range;
    float outer_range;
    char pad_14[0x14];
    float volume;
} SoundInfo;

typedef struct {
    char pad_00[0x10];
    float range;
} SoundGroup;

typedef struct {
    char pad_00[0x14];
    float volume;
    char pad_18[0xC];
    Vec3 position;
} Voice;

extern SoundInfo D_0015D5C8[];
extern char D_0016C5D8[];
extern unsigned int D_00170C08[8];
extern Listener D_00177D78;
extern World D_002A8B58;
extern Vec3 D_002ECBA8;
extern Voice *D_002F2CF0;
extern int D_002F2D08;
extern SoundGroup D_002F2FE0[];

extern int rand(void);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *granted, int stream, int count);
extern void func_115318(int index, Vec3 *position, char *style, Vec3 *direction);
extern void *func_12B2C0(int sound, SoundGroup *group, const Vec3 *position, Voice **voice, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(Voice **voice, int sound);
extern void func_137228(Vec3 *position, Vec3 *direction, void *hit);

static __inline__ float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Abs(float x)
{
    return fabsf(x);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Square3(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ unsigned char HasVoice(Voice *const *voice)
{
    return *voice != 0;
}

static __inline__ void PlayNear(int sound, const Vec3 *position, Voice **voice, float volume)
{
    Listener *listener;
    SoundGroup *group;
    SoundInfo *info;

    if (voice != 0 && *voice != 0)
        func_12B488(voice, sound);
    listener = &D_00177D78;
    group = &D_002F2FE0[sound];
    if (DistanceSquared(&listener->position, position) > group->range)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, position, voice, info->inner_range, info->outer_range, info->volume * volume, info->pitch);
}

static __inline__ void PlayOnce(int sound, const Vec3 *position, Voice **voice)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    SoundInfo *info;

    if (DistanceSquared(&listener->position, position) > group->range)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, position, voice, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static __inline__ void UpdateSound(int sound, Voice **voice, const Vec3 *position)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    float distance = DistanceSquared(&listener->position, position);

    if (*voice != 0) {
        (*voice)->position = *position;
        if (group->range <= distance)
            func_12B488(voice, sound);
    } else if (distance < group->range) {
        SoundInfo *info = &D_0015D5C8[sound];

        func_12B2C0(sound, group, position, voice, info->inner_range, info->outer_range, info->volume, info->pitch);
    }
}

static __inline__ void SetVolume(int sound, Voice **voice, float volume)
{
    if (*voice != 0)
        (*voice)->volume = D_0015D5C8[sound].volume * volume;
}

static __inline__ float Nearness(float x)
{
    x += Abs(x);
    return (x + 28.0f - Abs(28.0f - x)) * 0.25f;
}

static __inline__ void Draw(Batch *head, int count)
{
    int stream = D_002F2D08;
    float seed = (float)rand();
    int granted;
    Particle *particle = func_07B5A8(&granted, stream, count);
    Particle *last;
    Batch *batch;

    if (granted == 0)
        return;
    last = particle + granted;
    count -= granted;
    for (batch = head->next; batch != head; batch = batch->next) {
        Debris *debris = &batch->items[batch->first];
        Debris *end = debris + batch->count;

        for (; debris != end; debris++) {
            float x = debris->position.x;
            float y = debris->position.y;
            float z = debris->position.z;
            int left = 1;

            while (left > 0) {
                int size;
                float next;
                float dx;
                float dy;
                float dz;
                int index;

                if (particle == last) {
                    int more;

                    particle = func_07B5A8(&more, stream, count);
                    if (more == 0)
                        return;
                    last = particle + more;
                    count -= more;
                }
                next = NextRandom(seed);
                dx = seed * 1.8626451769865326e-10f + -0.2f;
                dy = next * 1.8626451769865326e-10f + -0.2f;
                next = NextRandom(next);
                dz = next * 1.8626451769865326e-10f + -0.2f;
                next = NextRandom(next);
                size = (int)(next * 7.450580596923828e-09f + 40.0f);
                next = NextRandom(next);
                index = (int)(next * 3.7206335781911866e-09f + 0.0f);
                seed = next;
                Set(&particle->position, x + dx, y + dy, z + dz);
                particle->size = size << 24;
                particle->color = D_00170C08[index] | (0xFF - 0xFF % size) << 24;
                particle++;
                left--;
            }
        }
    }
}

void func_121D40(Batch *head)
{
    float center_x = D_002A8B58.center.x;
    float center_y = D_002A8B58.center.y;
    float center_z = D_002A8B58.center.z;
    float reach = D_002A8B58.radius * D_002A8B58.radius;
    float loudness = 0.0f;
    int count = 0;
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Debris *debris = &batch->items[batch->first];
        Debris *end = debris + batch->count;
        int left;

        do {
            float life = debris->life - debris->decay;

            if (life <= 0.0f) {
                *debris = *--end;
            } else {
                float x = debris->position.x + debris->velocity.x;
                float y = debris->position.y + debris->velocity.y;
                float z = debris->position.z + debris->velocity.z;
                float distance;

                Set(&debris->position, x, y, z);
                distance = Square3(center_x - x, center_y - y, center_z - z);
                if (distance < reach) {
                    Vec3 position;
                    Vec3 direction;
                    Vec3 back;

                    Set(&position, x, y, z);
                    Scale(&direction, 1.0f / Sqrt(LengthSquared(&debris->velocity)), &debris->velocity);
                    Negate(&back, &direction);
                    func_115318(1, &position, D_0016C5D8, &back);
                    PlayOnce(0x1C, &position, 0);
                    func_137228(&position, &direction, debris->type->hit);
                    *debris = *--end;
                } else {
                    if (distance < 400.0f)
                        loudness += Nearness(20.0f - Sqrt(distance));
                    debris->life = life;
                    debris++;
                }
            }
        } while (debris != end);
        left = end - &batch->items[batch->first];
        batch->count = left;
        count += left;
    }
    loudness *= 0.01428571436554193f;
    if (loudness > 0.02f) {
        float one = 1.0f;

        loudness = *Min(&loudness, &one);
        if (!HasVoice(&D_002F2CF0))
            PlayNear(0x1A, &D_002ECBA8, &D_002F2CF0, loudness);
        else
            UpdateSound(0x1A, &D_002F2CF0, &D_002ECBA8);
        SetVolume(0x1A, &D_002F2CF0, loudness);
    } else {
        func_12B488(&D_002F2CF0, 0x1A);
    }
    if (count > 0) {
        Draw(head, count);
    }
}
