/* RAC5 role
 * Symbol: func_1483A0
 * Name: Acidbomb_Splash
 * Kind: descriptive
 * Subsystem: Weapons / Acid Bomb
 * Confidence: high
 * Behavior: Finds up to 32 objects within the given radius of the bomb and
 *   handles each one that is not the player's own body and has a damage
 *   callback. It deals the damage of the given row of the damage table, halved
 *   when the row's kind is 2, from the bomb's position. While the bomb is in
 *   mode 1 it also throws one drop from a random side of the target. It
 *   reports the hit to the player, marks the target when upgrade 7 of weapon 4
 *   is owned, and with upgrade 8 attaches a seeker and plays a sound when the
 *   result is 2.
 * Evidence: The update slot of the Acidbomb class, at LEVEL_01:0x136740,
 *   calls it for the burst. D_002629D8 is the shared damage table, func_025518
 *   tests an upgrade of a weapon, func_1499D0 attaches a seeker and
 *   func_215678 creates the drop. The effect of func_07B458 on the target is
 *   not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x149668
 */

/* LEVEL_08.REL:0x149668 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x2C];
    float radius;
    char pad30[4];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x18];
    int (*damage)(Object *target, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Object *source, float amount);
} Model;

typedef struct {
    char pad00[0xF8];
    int slot;
    char padFC[0x59C - 0xFC];
    Object *body;
} Player;

typedef struct {
    Player *player;
    char pad04[0x44];
    unsigned int level;
} State;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
};

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad00[0x14];
    float volume_near;
    float volume_far;
    float range_near;
    float range_far;
} Sound;

extern Sound *D_0024FF90[];
extern void *D_0024FF9C;
extern float D_00261B08[3];
extern DamageInfo D_002629D8[];
extern int D_00264D48[];

extern float cosf(float x);
extern int rand(void);
extern float sinf(float x);
extern int func_0167E8(Player *player, int weapon, Object *target, int result);
extern int func_01CD60(Object **out, int max, const Vec3 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_025518(int weapon, int upgrade, int slot);
extern long func_07B240(Object *target);
extern void func_07B458(Object *target, int index, int weapon, float time, Player *player);
extern void func_088940(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume_near, float volume_far, float range_near, float range_far);
extern int func_1499D0(Object *target, Object *source, int color);
extern void func_215678(void *system, const Vec3 *position, const float *direction, float size, float speed, float spread, float time, int color, float fade, float gravity);

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ const float *Hold(float *slot, float value)
{
    *slot = value;
    return slot;
}

static __inline__ float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static __inline__ int Damage(Object *target, int index, const Vec3 *point, const Vec3 *direction, Object *source)
{
    const DamageInfo *info = &D_002629D8[index];

    float amount = DamageOf(info);

    return target->model->damage(target, info->element, info->hit_class, point, direction, source, amount);
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume_near, sound->volume_far, sound->range_near, sound->range_far);
}

void func_1483A0(Object *object, int index, float radius)
{
    State *state = object->state;
    Player *player = state->player;
    const Vec3 *center = &object->position;
    Object *found[32];
    unsigned int count = func_01CD60(found, 32, center, 0x129, 0x101, 0x3F, 1, radius);
    unsigned int i;

    if (count == 0)
        return;
    for (i = 0; i < count; i++) {
        Object *target = found[i];
        const Vec3 *place = &target->position;
        Vec3 direction;
        int upgraded;
        int result;

        if (player->body == target)
            continue;
        Subtract(&direction, place, center);
        if (target->model->damage == 0)
            continue;
        upgraded = state->level >= 3;
        if (object->mode == 1) {
            float angle = Random() * 2.0f * 3.1415927f;
            float smallest;
            float size;
            float distance;
            float speed;
            Vec3 side;
            Vec3 position;

            side.x = cosf(angle);
            side.z = sinf(angle);
            side.y = 0.2f;
            size = *Larger(&target->model->parts[target->part].radius, Hold(&smallest, 0.5f));
            distance = RandomRange(size * 0.5f, size);
            position.x = place->x + side.x * distance;
            position.y = place->y + side.y * distance;
            position.z = place->z + side.z * distance;
            speed = RandomRange((0.05000000447034836f * STEP), 0.24000001f);
            func_215678(D_0024FF9C, &position, D_00261B08, 0.012f, speed, 0.2f, 12.500249f, D_00264D48[upgraded], (5.0000996589660645f / STEP), 0.0f);
        }
        result = Damage(target, index, center, &direction, object);
        func_0167E8(state->player, 4, target, result);
        if (func_025518(4, 7, player->slot) && func_07B240(target) && result)
            func_07B458(target, 17, 4, (90.00179290771484f / STEP), state->player);
        if (object->mode == 1 && func_025518(4, 8, player->slot) && result == 2
            && func_1499D0(target, object, D_00264D48[upgraded]))
            PlaySound(object, D_0024FF90[2]);
    }
}
