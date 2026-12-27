/* RAC5 role
 * Symbol: func_199540
 * Name: SetOttoState
 * Kind: descriptive
 * Subsystem: Enemies / Boss Otto
 * Confidence: high
 * Behavior: Changes the state of the boss Otto. It first undoes what belongs
 *   to the old state, such as flags, a cooldown, a turn rate and up to two
 *   spawned weapon objects, then starts the animation, movement mode, timer
 *   and other effects of the new state and stores the new state byte.
 * Evidence: The damage handler at LEVEL_10:0x199130 and the class callbacks
 *   of Otto call this function with a state number. func_1993F0 starts an
 *   animation with a blend time, func_199438 sets the movement mode and
 *   func_07CCA0 releases a weapon object. The names of the single states are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x19A9F0
 */

/* LEVEL_10.REL:0x19A9F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad_00[0x1C];
    int phase;
    char pad_20[0x10];
    float shield;
    char pad_34[4];
    float turn_rate;
    unsigned short shots;
    unsigned short pattern;
    Object *first_weapon;
    Object *second_weapon;
    Vec3 aim_offset;
    char pad_54[0x100];
    float cooldown;
    char pad_158[0xC];
    unsigned char started;
} Data;

typedef struct {
    char pad_00[0x30];
    char *group;
} Settings;

struct Object {
    char pad_00[0x45];
    unsigned char state;
    unsigned char step;
    char pad_47[0xD];
    Settings *settings;
    Data *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

extern Sound *D_003A02DC;
extern float D_0022DD38[];

extern int rand(void);
extern void func_0B3490(int value);
extern void func_07CCA0(Object *object, int notify);
extern void func_023C10(int first, int second);
extern void func_081000(Object *object, Sound *sound, int *voice, int loop, int c4, int b1, int priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern int func_027B98(void);
extern void func_1993F0(Object *object, int animation, float blend);
extern void func_199438(Object *object, int mode);
extern void func_17F690(char *group);
extern void func_1A6BE8(Object *weapon);
extern void func_1A6C08(Object *weapon, int side);
extern Vec3 *func_019968(void);
extern void func_1A57D0(Object *weapon, Vec3 *target);

static __inline__ void ResetTurnRate(Data *data)
{
    if (data->phase == 5)
        data->turn_rate = 37.5f;
    else
        data->turn_rate = 50.0f;
}

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_081000(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

static __inline__ float RandomFloat(float range)
{
    return rand() * 4.656612873077393e-10f * range;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_199540(Object *object, unsigned char state)
{
    Data *data = object->data;
    Settings *settings = object->settings;

    switch (object->state) {
    case 1:
        object->flags &= ~0x20;
        object->flags |= 0x40000;
        func_0B3490(0);
        break;
    case 13:
        data->cooldown = (10.0f / STEP);
        break;
    case 21:
        data->cooldown = 50.0f;
        break;
    case 11:
    case 12:
    case 17:
    case 18:
        if (state != 11 && state != 12 && state != 17 && state != 18) {
            if (data->first_weapon) {
                func_07CCA0(data->first_weapon, 1);
                data->first_weapon = 0;
            }
        }
        ResetTurnRate(data);
        break;
    case 19:
    case 20:
        if (state != 19 && state != 20) {
            if (data->second_weapon) {
                func_07CCA0(data->second_weapon, 1);
                data->second_weapon = 0;
            }
        }
        ResetTurnRate(data);
        break;
    case 9:
    case 10:
    case 15:
    case 16:
        ResetTurnRate(data);
        break;
    }

    switch (state) {
    case 1:
        object->flags |= 0x20;
        object->flags &= ~0x40000;
        break;
    case 2:
        func_1993F0(object, 0, 0.15f);
        func_199438(object, 1);
        break;
    case 3:
        if (!data->started) {
            func_023C10(0, 1);
            data->started = 1;
        }
        PlaySound(object, D_003A02DC);
        data->shield = D_0022DD38[func_027B98()];
        func_1993F0(object, 8, 0.15f);
        func_199438(object, 2);
        break;
    case 4:
        func_1993F0(object, 2, 0.15f);
        if (data->phase != 5)
            func_199438(object, 3);
        break;
    case 5:
        if (settings->group)
            func_17F690(settings->group);
        func_1993F0(object, 9, 0.15f);
        func_199438(object, 3);
        break;
    case 6:
        func_1993F0(object, 10, 0.0f);
        func_199438(object, 4);
        break;
    case 7:
        func_1993F0(object, 11, 0.0f);
        func_199438(object, 1);
        break;
    case 8:
        func_1993F0(object, 1, 0.15f);
        func_199438(object, 1);
        break;
    case 9:
        func_1993F0(object, 3, 0.15f);
        object->step = 0;
        object->timer = 20.0f;
        break;
    case 11:
        func_1993F0(object, 6, 0.15f);
        object->step = 0;
        object->timer = 20.0f;
        break;
    case 12:
        func_1993F0(object, 7, 0.0f);
        if (data->first_weapon)
            func_1A6BE8(data->first_weapon);
        break;
    case 13:
        func_1993F0(object, 18, 0.15f);
        func_199438(object, 1);
        break;
    case 14:
    case 21:
        func_1993F0(object, 12, 0.15f);
        func_199438(object, 5);
        break;
    case 15:
        func_1993F0(object, 3, 0.15f);
        if (object->state == 16) {
            object->timer = 20.0f;
        } else {
            data->shots = 0;
            data->pattern = Random(3);
            object->timer = 20.0f;
        }
        object->step = 0;
        break;
    case 10:
    case 16:
        func_1993F0(object, 5, 0.15f);
        break;
    case 17:
        func_1993F0(object, 6, 0.15f);
        data->shots = 0;
        data->pattern = RandomFloat(100.0f) < 50.0f;
        object->timer = 20.0f;
        break;
    case 18:
        if (data->pattern) {
            func_1993F0(object, 17, 0.15f);
            if (data->first_weapon)
                func_1A6C08(data->first_weapon, 1);
        } else {
            func_1993F0(object, 16, 0.15f);
            if (data->first_weapon)
                func_1A6C08(data->first_weapon, 0);
        }
        data->shots++;
        break;
    case 19:
        func_1993F0(object, 13, 0.15f);
        object->step = 0;
        object->timer = 20.0f;
        break;
    case 20:
        func_1993F0(object, 15, 0.15f);
        if (data->second_weapon) {
            Vec3 target;

            Add(&target, func_019968(), &data->aim_offset);
            func_1A57D0(data->second_weapon, &target);
            data->second_weapon = 0;
        }
        break;
    case 22:
        func_1993F0(object, 19, 0.15f);
        func_199438(object, 4);
        break;
    case 23:
        object->timer = 50.0f;
        func_199438(object, 1);
        break;
    }
    object->state = state;
}
