/* RAC5 role
 * Symbol: func_1419C0
 * Name: CrossbowShot::strike
 * Kind: inferred
 * Subsystem: Multiplayer / Crossbow
 * Confidence: high
 * Behavior: Applies the impact of a crossbow shot. When the shot has a
 *   target that can be damaged and that it has not hit before, it computes the
 *   direction to the target, calls the damage callback of the target's class
 *   with an amount that depends on the level and on the homing flag, adds the
 *   target to the list of up to four hit objects and reports the hit to the
 *   owner with func_015458. Without such a target it calls func_141CD0 at the
 *   position of the shot. In all cases it plays sound 2 and starts the effect
 *   of the configuration there. Returns nothing.
 * Evidence: The accepted update of the class CrossbowShot at
 *   LEVEL_16:0x1411D0 calls this function when the shot is triggered and
 *   copies the same target list to child shots. D_001CDC28 is the damage table
 *   used by other weapons. The method name is an inference.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1419C0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1419C0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*damage)(Object *target, int element, int hit_class, const Vec3 *from, const Vec3 *way, Object *source,
                  float amount);
} Class;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Player Player;

typedef struct {
    unsigned int colour;
    int pad_04;
    float homing_factor;
    unsigned int effect;
} BoltConfig;

typedef struct {
    Player *owner;
    Object *target;
    unsigned int level;
    BoltConfig *config;
    char pad_10[0x208];
    Object *targets[4];
    char pad_228[0x34];
    unsigned char homing;
    char pad_25D[0x0A];
    unsigned char target_count;
} Shot;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    float scale;
    Class *class;
    char pad_44[0x04];
    void *skeleton;
    char pad_4C[0x0C];
    Shot *shot;
};

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

extern const DamageInfo D_001CDC28[];
extern float D_001E0630;

extern float sqrtf(float x);
extern int func_015458(Player *player, int kind, Object *object, int result);
extern unsigned int func_021B90(unsigned int index);
extern void func_0732F8(Object *object, Vec3 *position, int follow, int drift);
extern void func_073518(Object *object, Sound *sound, float volume, float pitch, float near_distance, float far_distance,
                        int a, int b, int c, int d, int e, int f);
extern void func_0DAC90(unsigned int index, Vec3 *position);
extern void func_141CD0(Object *object, Vec3 *position);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float length = Sqrt(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline float Amount(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
        return info->amount;
    case 1:
    case 2:
        return D_001E0630 * info->amount;
    default:
        return info->amount;
    }
}

static inline int WasHit(Shot *shot)
{
    Object **item = shot->targets;
    Object **end = item + shot->target_count;
    int hit = 0;

    while (item != end) {
        Object *previous = *item;

        if (shot->target == previous) {
            hit = 1;
            break;
        }
        item++;
    }
    return hit;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0) {
        func_073518(object, sound, sound->volume, sound->pitch, sound->near_distance, sound->far_distance, 0, 0, 0, 0, 0, 1);
    }
}

void func_1419C0(Object *object)
{
    Shot *shot = object->shot;
    Vec3 position;

    if (shot->target != 0 && shot->target->skeleton != 0 && shot->target->class != 0 &&
        shot->target->class->damage != 0) {
        if (!WasHit(shot)) {
            Vec3 way;
            const DamageInfo *info;
            float amount;
            int result;
            int homing;
            int kind;

            Subtract(&way, &shot->target->position, &object->position);
            Normalize(&way);
            func_0732F8(object, &position, 0, 0);
            homing = shot->homing;
            kind = homing ? 0x9E : 0xA6;
            info = &D_001CDC28[kind + shot->level];
            if (homing) {
                amount = Amount(info) * shot->config->homing_factor;
            } else {
                amount = Amount(info);
            }
            result = shot->target->class->damage(shot->target, info->element, info->hit_class, &object->position, &way,
                                                 object, amount);
            if (shot->target_count < 4) {
                shot->targets[shot->target_count] = shot->target;
                shot->target_count++;
            }
            func_015458(shot->owner, 9, shot->target, result);
        }
    } else {
        Copy(&position, &object->position);
        func_141CD0(object, &position);
    }
    PlaySound(object, (Sound *)func_021B90(2));
    func_0DAC90(shot->config->effect, &position);
}
