/* RAC5 role
 * Symbol: func_100F60
 * Name: GCSBOMBER_Update
 * Kind: descriptive
 * Subsystem: Giant Clank / Bomber enemy
 * Confidence: high
 * Behavior: Updates every live bomber of a troupe for one frame: runs its
 *   state callbacks, its motor, recoil and knock transforms, registers it as a
 *   target, moves its five jets, lets the thrust follow its target like a
 *   damped spring and updates the engine sound. A bomber without health grants
 *   a reward and explodes, and is moved to the free list. The jets of the
 *   remaining bombers are then queued for drawing.
 * Evidence: D_0016FB00 is the state table and D_0015C380 the settings of the
 *   five jets; func_100CE0 and func_100E08 destroy and explode one bomber. The
 *   very similar function in OpenRAC/rac-sac-decomp, without the sound, is
 *   named GCSBOMBER_Update and calls functions with these roles.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x102190
 */

/* LEVEL_15.REL:0x102190 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct Particle Particle;

typedef struct {
    char pad00[0x14];
    float volume;
    char pad18[0x0C];
    Vec3 position;
} Voice;

typedef struct {
    Voice *voice;
    void *next;
    void *previous;
} VoiceLink;

typedef struct {
    char pad00[0x30];
    Vec3 old_position;
    Vec3 old_direction;
    Vec3 position;
    Vec3 direction;
    char pad60[8];
} Model;

struct Particle {
    Particle *next;
    int state;
    char pad08[0x58];
    Transform basis;
    Transform rotation;
    Transform transform;
    unsigned char flag;
    unsigned char reset;
    short type;
    char child[0x110];
    Vec3 sample_position;
    char pad210[0x18];
    float scale;
    float life;
    float health;
    float age;
    char pad238[8];
    const void *callbacks;
    Model models[5];
    float fade;
    float fade_speed;
    float fade_target;
    char preset_a[0x24];
    char preset_b[0x1C];
    VoiceLink voice;
};

typedef struct {
    void (*callback[7])(Particle *particle);
} StateCallbacks;

typedef struct {
    StateCallbacks *table;
    int count;
} CallbackTable;

typedef struct {
    Particle *active;
    Particle *free;
} ParticleList;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    ParticleList *list;
    int count;
} Block;

typedef struct {
    char pad00[8];
    Block *blocks;
} Pool;

typedef struct {
    Vec3 position;
    float radius;
    int kind;
    const void *source;
} Record;

typedef struct {
    char pad000[0x174];
    Record *records;
    int count;
} Targets;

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
    Vec3 position;
} Listener;

typedef struct {
    char pad00[8];
    float low;
    float span;
    char shape[1];
} ModelSetup;

extern ModelSetup *D_0015C380[5];
extern SoundInfo D_0015D5C8[];
extern Vec3 D_0016FAC0[5];
extern CallbackTable D_0016FB00;
extern Listener D_00177D78;
extern const float D_002ECF10;
extern SoundGroup D_002F2FE0[];
extern Targets D_002F3D20;

extern float fabsf(float x);
extern char *func_0D0728(char *out, Model *model, char *shape, int mode, Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *position, float brightness);
extern void func_0EABF0(Vec3 *out, Transform *transform, Vec3 *in);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);
extern void func_0EC5C0(Transform *out, Transform *a, Transform *b);
extern void func_0ECD00(Transform *out, void *unused, const Transform *in, float x, float y, float z);
extern void func_0F6E90(int kind, int type, Vec3 *position, float radius);
extern void func_0FCF38(Transform *out, char *queue);
extern void func_0FD8B0(Transform *out, char *preset, float step);
extern void func_0FDA50(Transform *out, char *preset);
extern void func_100CE0(Particle *particle);
extern void func_100E08(Particle *particle);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *position, VoiceLink *out, float inner_range, float outer_range, float volume, float pitch);
extern void func_12B488(VoiceLink *link, int sound);
extern void func_13EB68(Model *model, ModelSetup *setup, float amount);
extern char *func_13ECD8(int count);
extern void func_13ECF8(ModelSetup *setup, int count);

static __inline__ unsigned char HasFlag(const Particle *particle, int flag)
{
    return (particle->flag & flag) != 0;
}

static __inline__ unsigned char HasRoom(void)
{
    return D_002F3D20.count < 256;
}

static __inline__ void Resize(Transform *out, const Transform *in, float scale)
{
    func_0ECD00(out, 0, in, scale, scale, scale);
}

static __inline__ void Call(Particle *particle, int slot)
{
    StateCallbacks *entry = &D_0016FB00.table[particle->state];

    if (entry->callback[slot])
        entry->callback[slot](particle);
}

static __inline__ float Min(const float *a, const float *b)
{
    return (*a + *b - fabsf(*b - *a)) * 0.5f;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Store(Record *record, const Vec3 *position, const void *source, float radius, int kind)
{
    record->position = *position;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static __inline__ void AddTarget(const Vec3 *position, const void *source, float radius, int kind)
{
    if (HasRoom()) {
        Store(&D_002F3D20.records[D_002F3D20.count], position, source, radius, kind);
        D_002F3D20.count++;
    }
}

static __inline__ void Approach(float *value, float *speed, float target, float step)
{
    float offset = *value - target;
    float push = (*speed + offset * (0.5f * STEP)) * step;
    float next = push + offset * step;

    *speed = push - next * (0.5f * STEP);
    *value = next + target;
}

static __inline__ void MoveModel(Model *model, Transform *transform, Vec3 *offset, const Vec3 *forward)
{
    Copy(&model->old_position, &model->position);
    Copy(&model->old_direction, &model->direction);
    func_0EABF0(&model->position, transform, offset);
    Negate(&model->direction, forward);
}

static __inline__ Listener *Hero(void)
{
    return &D_00177D78;
}

static __inline__ void UpdateSound(int sound, VoiceLink *link, Vec3 *position, float amount)
{
    float volume = amount * D_0015D5C8[sound].volume;
    Voice *voice = link->voice;

    if (voice) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (volume < 0.015625f || DistanceSquared(&Hero()->position, position) >= group->range) {
            func_12B488(link, sound);
        } else {
            voice->position = *position;
            voice->volume = volume;
        }
    } else if (volume > 0.015625f) {
        SoundGroup *group = &D_002F2FE0[sound];

        if (DistanceSquared(&Hero()->position, position) < group->range) {
            SoundInfo *info = &D_0015D5C8[sound];

            func_12B2C0(sound, group, position, link, info->inner_range, info->outer_range, info->volume * volume, info->pitch);
        }
    }
}

void func_100F60(Pool *pool)
{
    Transform transform;
    Block *block;
    int total = 0;

    for (block = pool->blocks; block; block = block->next) {
        ParticleList *list = block->list;
        Particle **link = &list->active;
        Particle *particle = list->active;
        int count = block->count;

        while (particle) {
            Particle *next;
            float scale;
            float radius;
            unsigned int i;

            particle->life -= 1.0f;
            next = particle->next;
            Call(particle, 4);
            func_0FCF38(&particle->rotation, particle->child);
            func_0FD8B0(&transform, particle->preset_a, 1.0f);
            func_0EC3A0(&particle->rotation, &particle->rotation, &transform);
            func_0FDA50(&transform, particle->preset_b);
            func_0EC5C0(&particle->rotation, &particle->rotation, &transform);
            scale = particle->scale;
            func_0EC3A0(&transform, &particle->rotation, &particle->basis);
            Resize(&particle->transform, &transform, particle->scale);
            radius = scale * 7.5f;
            if (particle->health <= 0.0f) {
                if (HasFlag(particle, 1))
                    goto remove;
                goto burst;
            }
            Call(particle, 5);
            AddTarget(&particle->transform.position, &particle->callbacks, radius, 0x1F);
            Call(particle, 6);
            Approach(&particle->fade, &particle->fade_speed, particle->fade_target, D_002ECF10);
            for (i = 0; i < 5; i++)
                MoveModel(&particle->models[i], &particle->transform, &D_0016FAC0[i], &transform.axis[2]);
            UpdateSound(0x13, &particle->voice, &particle->transform.position, particle->fade);
            {
                float age = particle->age + (0.15f * STEP);
                float one = 1.0f;

                particle->age = Min(&age, &one);
            }
            link = &particle->next;
            goto done;
        burst:
            func_0F6E90(4, particle->type, &particle->transform.position, radius);
            func_100E08(particle);
        remove:
            count--;
            func_100CE0(particle);
            *link = next;
            particle->next = list->free;
            list->free = particle;
        done:
            particle = next;
        }
        block->count = count;
        total += count;
    }
    if (total > 0) {
        int models = total * 5;
        char *out = func_13ECD8(models);

        if (out) {
            Block *current;

            for (current = pool->blocks; current; current = current->next) {
                Particle *particle;

                for (particle = current->list->active; particle; particle = particle->next) {
                    float fade = particle->fade;
                    unsigned int i;

                    for (i = 0; i < 5; i++) {
                        Model *model = &particle->models[i];
                        ModelSetup *setup = D_0015C380[i];

                        func_13EB68(model, setup, fade);
                        out = func_0D0728(out, model, setup->shape, 2, &particle->transform.axis[0], &particle->transform.axis[1],
                                          &particle->transform.axis[2], &model->position, setup->low + setup->span * fade);
                    }
                }
            }
            func_13ECF8(D_0015C380[0], models);
        }
    }
}
