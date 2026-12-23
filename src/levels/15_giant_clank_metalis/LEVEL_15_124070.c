/* RAC5 role
 * Symbol: func_124070
 * Name: UpdateShotParticles
 * Kind: descriptive
 * Subsystem: Giant Clank / Shots
 * Confidence: high
 * Behavior: Per-step update of one kind of shot kept as particles. It walks
 *   the shots of every group in a circular list. A shot whose time is used up
 *   is replaced by the last one of its group. For the others it lowers the
 *   time, computes the position on the path and sweeps a sphere along the
 *   velocity against the targets. When a target is hit it starts an effect at
 *   the contact point with settings filled in by the class of the target,
 *   plays sound 8 when the listener is near enough, and drops the shot. The
 *   new count is stored in the group. Returns nothing.
 * Evidence: The function at LEVEL_15:0x124840 passes this address as the
 *   update callback together with the entry size 32 when it creates the
 *   particle type. func_133658 collects the items along a swept sphere,
 *   func_133BA8 returns the target that was hit, func_115318 starts an effect
 *   and func_12B2C0 a sound. What the second method of the target class writes
 *   is only known from its use as the settings argument.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x124070, LEVEL_21.REL + 0x124070; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x124070 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target Target;

typedef struct {
    void *act;
    void (*describe)(char *out, Target *target);
} TargetClass;

struct Target {
    TargetClass *type;
};

typedef struct {
    char pad00[8];
    float radius;
    char pad0C[0x14];
    float rate;
    char pad24[0xC];
    float length;
    float scale;
} ShotStyle;

typedef struct {
    float time;
    Vec3 position;
    Vec3 velocity;
    ShotStyle *style;
} Shot;

typedef struct Group {
    char pad00[4];
    struct Group *next;
    Shot *items;
    unsigned short first;
    unsigned short count;
} Group;

typedef struct {
    void *sound;
    void *next;
    void *prev;
    int voice_count;
    float range_squared;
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
    char pad000[0x17C];
    void **items;
} Collision;

extern SoundInfo D_0015D5C8[];
extern char D_00170C28[];
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];
extern Collision D_002F3D20;

extern void func_115318(int index, float *position, char *settings, float *direction);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *position, void **out, float inner_range, float outer_range, float volume, float pitch);
extern int func_133658(Vec3 *start, Vec3 *direction, float length, float radius, unsigned int mask, unsigned int value);
extern Target *func_133BA8(float *out, Vec3 *hit, Vec3 *normal, Vec3 *start, Vec3 *direction, float length, float radius, const void *context, void **list, int count);

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void PlayNear(int sound, Vec3 *position, void **out)
{
    Listener *listener = &D_00177D78;
    SoundGroup *group = &D_002F2FE0[sound];
    SoundInfo *info;

    if (DistanceSquared(&listener->position, position) > group->range_squared)
        return;
    info = &D_0015D5C8[sound];
    func_12B2C0(sound, group, position, out, info->inner_range, info->outer_range, info->volume, info->pitch);
}

static inline Target *Sweep(float *out, Vec3 *hit, Vec3 *normal, Vec3 *start, Vec3 *direction, float radius, float length, const void *context, unsigned int mask, unsigned int value)
{
    int count = func_133658(start, direction, length, radius, mask, value);

    if (count != 0)
        return func_133BA8(out, hit, normal, start, direction, length, radius, context, D_002F3D20.items, count);
    return 0;
}

void func_124070(Group *list)
{
    Group *group;

    for (group = list->next; group != list; group = group->next) {
        Shot *shot = group->items + group->first;
        Shot *last = shot + group->count;

        do {
            float time = shot->time;

            if (time <= 0.0f) {
                last--;
                *shot = *last;
            } else {
                ShotStyle *style = shot->style;
                Vec3 start;
                Vec3 direction;
                Vec3 hit;
                Vec3 normal;
                char settings[16];
                float distance;
                Target *target;

                shot->time = time - style->rate;
                AddScaled(&start, &shot->position, &shot->velocity, time);
                Scale(&direction, &shot->velocity, style->scale);
                target = Sweep(&distance, &hit, &normal, &start, &direction, style->radius, style->length, D_00170C28, 0, 0);
                if (target) {
                    target->type->describe(settings, target);
                    func_115318(0, &hit.x, settings, &normal.x);
                    PlayNear(8, &hit, 0);
                    last--;
                    *shot = *last;
                } else {
                    shot++;
                }
            }
        } while (shot != last);
        group->count = last - (group->items + group->first);
    }
}
