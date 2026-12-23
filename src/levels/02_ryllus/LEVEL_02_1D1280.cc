/* RAC5 role
 * Symbol: func_1D1280
 * Name: SproutUpdate
 * Kind: descriptive
 * Subsystem: Actors / Sprout
 * Confidence: high
 * Behavior: Update callback of a sprout, a state machine with fourteen
 *   states. The plant grows, waits, walks along its path towards the player
 *   while it stays outside a minimum distance, runs along a second path to an
 *   item it wants, plants itself, creates the grown plant and later goes back
 *   to its first place. After each step it limits the position to the path
 *   area and moves the bounds in the object grid. While it is in one of the
 *   walking or waiting states and the player is in its area it draws a marker
 *   and clears one bit of the player record, and it sets the bit again when
 *   that ends.
 * Evidence: The class table of the level names this function as the update
 *   callback of the class Sprout; its activate callback is LEVEL_02_1D0E38.c,
 *   which uses the same runtime record. func_1D2468 changes the state,
 *   func_1D1CF8 accepts an item as the new goal, func_1D20B8 creates the grown
 *   plant and func_1D1E60 puts the plant back at its first place. The meaning
 *   of the cleared bit at 0x960 of the player record is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D1280; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D1280 */
struct Vec2 {
    float x, z;
};

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Volume;

struct Part {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x1C];
};

struct Model {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
};

struct Config;
struct Runtime;

struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad_46[0xE];
    Config *config;
    Runtime *runtime;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

struct Bounds {
    unsigned short handle;
    char pad_02;
    unsigned char active_pool;
    Moby *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad_21;
    unsigned short extra_flags;
};

struct Path {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
};

struct Config {
    char pad_00[0x10];
    float speed_x;
    float speed_z;
    char pad_18[0x17];
    unsigned char flying;
    char pad_30[4];
    Volume *area;
    Path *path;
    Moby *item;
    Moby *door;
};

struct Runtime {
    char segments[0x120];
    Bounds bounds;
    float limits[4];
    Vec3 origin;
    Moby *spawned;
    Moby *source;
    Moby *linked;
    int age;
    char pad_170;
    unsigned char player_near;
    unsigned char path_index;
};

struct Player {
    char pad_000[0x30];
    Vec4 position;
    char pad_040[0x920];
    unsigned long low_bits : 42;
    unsigned long allowed : 1;
    unsigned long high_bits : 21;
};

struct Pool {
    char pad_00[0x68];
};

struct Travel;

extern Player D_0024C650;
extern Pool D_00246BF8[];
extern float D_00222DC8;
extern int D_0021DE10;
extern char D_003B0258[];
extern Travel D_0023FCE0;
extern Travel D_0023FD00;
extern float D_0023FD0C[];

extern "C" float sqrtf(float x);
extern "C" float func_013750(Moby *moby, float *speed_x, float *speed_z, const float *target, float *settings);
extern "C" int func_032818(Config *config, const Vec4 *target, Vec4 *position);
extern "C" int func_032978(Config *config, Moby *moby, Travel *travel, unsigned int flags);
extern "C" void func_033308(Vec4 *position, float *limits);
extern "C" int func_034100(Config *config, Moby *moby, Travel *travel, unsigned int flags, int hit);
extern "C" float func_083378(void *moby);
extern "C" int func_0833A0(Moby *moby, int layer);
extern "C" int func_08B060(const Volume *volume, const float *point);
extern "C" void func_09B940(Pool *pool, Bounds *bounds, Vec3 *low, Vec3 *high, unsigned int flags);
extern "C" void func_09BF28(Pool *pool, unsigned int handle);
extern "C" void func_110B68(int sound, Vec4 *position, Vec4 *velocity, void *settings, float low, float high);
extern "C" void func_1805E0(Moby *moby);
extern "C" void func_1D1CF8(Moby *moby, Moby *item);
extern "C" void func_1D1E60(Moby *moby);
extern "C" void func_1D20B8(Moby *moby);
extern "C" void func_1D2468(Moby *moby, unsigned char old_state, unsigned char state);
extern "C" int func_1D2AB8(Moby *moby);
extern "C" void func_1D2B88(Moby *moby);
extern "C" void func_1D2BF0(Moby *moby, int animation, Travel *travel);
extern "C" Moby *func_1D33A8(void);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void SubFlat(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void AddFlat(Vec4 *position, const Vec2 *offset, float scale)
{
    position->x += offset->x * scale;
    position->z += offset->z * scale;
}

static inline Player *GetPlayer(void)
{
    return &D_0024C650;
}

static inline float Length(const Vec2 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static inline int IsLess(float a, float b)
{
    return a < b;
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09BF28(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline unsigned int GetFlags(Moby *moby)
{
    Part *part = &moby->model->parts[moby->part];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->option_0C == 0)
        flags = plain;
    if (part->option_10 != 0)
        flags |= 0x100;
    if (part->option_14 != 0)
        flags |= 0x200;
    if (moby->model->kind == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Insert(Bounds *bounds, unsigned int pool, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Release(&D_00246BF8[bounds->active_pool], &bounds->handle);
    bounds->active_pool = pool;
    func_09B940(&D_00246BF8[pool], bounds, low, high, flags);
}

static inline void UpdateBounds(Bounds *bounds)
{
    Moby *owner = bounds->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    Insert(bounds, bounds->pool, &low, &high, GetFlags(owner) | bounds->extra_flags);
}

static inline void Moved(Moby *moby)
{
    Runtime *runtime = moby->runtime;

    func_033308(&moby->position, runtime->limits);
    UpdateBounds(&runtime->bounds);
}

static inline void SetState(Moby *moby, int state)
{
    func_1D2468(moby, moby->state, state);
}

extern "C" void func_1D1280(Moby *moby)
{
    Runtime *runtime = moby->runtime;
    Config *config = moby->config;
    const Vec4 *target = &GetPlayer()->position;

    runtime->age++;
    switch (moby->state) {
    case 0:
        if (func_0833A0(moby, 0))
            SetState(moby, 1);
        break;
    case 1:
        break;
    case 2:
        func_013750(moby, &config->speed_x, &config->speed_z, &target->x, D_0023FD0C);
        if (func_0833A0(moby, 0))
            SetState(moby, func_1D2AB8(moby));
        break;
    case 3: {
        int state = func_1D2AB8(moby);

        if (state == 3) {
            if (func_1D33A8() == moby)
                SetState(moby, 13);
            else if (moby->timer <= 0.0f)
                SetState(moby, 4);
            else
                moby->timer -= 1.0f;
        } else {
            SetState(moby, state);
        }
        break;
    }
    case 4: {
        int state = func_1D2AB8(moby);

        if (state == 3) {
            if (func_1D33A8() == moby)
                SetState(moby, 13);
            else if (func_0833A0(moby, 0))
                SetState(moby, 3);
        } else {
            SetState(moby, state);
        }
        break;
    }
    case 5:
        func_1D2BF0(moby, 9, &D_0023FCE0);
        break;
    case 6:
        func_1D2BF0(moby, 8, &D_0023FD00);
        break;
    case 7: {
        int moving;
        Vec2 offset;
        float distance, reach;

        if (config->flying)
            moving = func_034100(config, moby, &D_0023FD00, 0, 0);
        else
            moving = func_032978(config, moby, &D_0023FD00, 0x40);
        SubFlat(&offset, &moby->position, &GetPlayer()->position);
        distance = Length(&offset);
        reach = D_00222DC8 + 0.8f;
        if (IsLess(distance, reach * reach)) {
            AddFlat(&moby->position, &offset, reach / sqrtf(distance) - 1.0f);
        } else if (!moving) {
            SetState(moby, 8);
        }
        Moved(moby);
        break;
    }
    case 8:
        if (func_083378(moby) >= 0.53333336f)
            func_110B68(D_0021DE10, &moby->position, &moby->up, D_003B0258, 0.0f, 0.7853982f);
        if (func_0833A0(moby, 0)) {
            if (config->door != 0 && (config->door->state == 1 || config->door->state == 2))
                SetState(moby, 9);
            else
                func_1D20B8(moby);
        }
        break;
    case 9:
        if (runtime->source == 0 || runtime->source->state == 0)
            break;
        func_1805E0(runtime->source);
        func_1D1E60(moby);
        break;
    case 10:
        if (runtime->spawned == 0 || !(runtime->spawned->flags & 6))
            break;
        func_1805E0(runtime->source);
        func_1D1E60(moby);
        break;
    case 11:
        if (func_0833A0(moby, 0))
            func_1D1E60(moby);
        break;
    case 12: {
        Path *path = config->path;

        func_032818(config, &path->points[runtime->path_index], &moby->position);
        if (!func_032978(config, moby, &D_0023FCE0, 0)) {
            runtime->path_index++;
            if (runtime->path_index >= path->count) {
                func_1D1CF8(moby, config->item);
                return;
            }
        }
        Moved(moby);
        break;
    }
    case 13: {
        int state = func_1D2AB8(moby);

        if (state == 3) {
            int moving;

            if (config->flying)
                moving = func_034100(config, moby, &D_0023FD00, 0, 0);
            else
                moving = func_032978(config, moby, &D_0023FD00, 0);
            if (!moving)
                SetState(moby, 3);
            Moved(moby);
        } else {
            SetState(moby, state);
        }
        break;
    }
    }
    if ((moby->state == 2 || moby->state == 3 || moby->state == 4 || moby->state == 13 || moby->state == 5 || moby->state == 6
         || moby->state == 7 || moby->state == 12)
        && func_08B060(config->area, &target->x)) {
        func_1D2B88(moby);
        D_0024C650.allowed = 0;
        runtime->player_near = 1;
    } else if (runtime->player_near) {
        D_0024C650.allowed = 1;
        runtime->player_near = 0;
    }
}
