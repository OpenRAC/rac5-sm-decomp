/* RAC5 role
 * Symbol: func_1BFD00
 * Name: UpdateMonsterRam
 * Kind: descriptive
 * Subsystem: Enemies / Monster ram
 * Confidence: high
 * Behavior: Per-frame update of a ram enemy. It counts two timers down and
 *   runs one of 21 states: patrol along its path, wait, look around, turn,
 *   charge, hit the player between 0.47 and 0.53 of the attack animation,
 *   return home, take damage and die. It changes state when an animation ends,
 *   when its alarm zone reports, or when the player comes within four units of
 *   a guard. While it patrols or walks home it refiles its bounds in the grid.
 * Evidence: The original class callback table names this slot
 *   MonsterRam::update; func_1C1258 changes the state and func_1C10C8 chooses
 *   the next one, func_031438 follows the path, func_01AE28 deals the tuned
 *   damage and func_09D778 and func_09D190 move the grid node. The names of
 *   the single states are read from their actions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BFD00; one complete USA placement
 */

/* LEVEL_08.REL:0x1BFD00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x0C];
    int collision;
    int trigger;
    int sensor;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Ram Ram;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
    Ram *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_pool;
    char pad_21;
    unsigned short extra;
    float goal[4];
    char pad_34[0x14];
    int cooldown;
    char pad_4C;
    unsigned char turns;
} Work;

typedef struct {
    char pad_00[8];
    float rate_x;
    float rate_z;
    char pad_10[0x1C];
    void *alarm_zone;
    int group;
    char pad_34[4];
    void *path;
    char pad_3C[2];
    unsigned char guards;
    char pad_3F;
    int slot;
    void *home_zone;
    int parent;
} Config;

struct Ram {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char part;
    unsigned char state;
    unsigned char step;
    char pad_47[0xD];
    Config *config;
    Work *work;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Player;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    float pad_00[8];
    float values[9][4][4];
} Tuning;

typedef struct {
    unsigned char values[4];
} Steps;

extern float D_002574C0;
extern int D_00259018;
extern Tuning D_00263A80;
extern int D_00264470;
extern float D_00271668[];
extern float D_002716A8[];
extern float D_00271708[];
extern Steps D_00271738;
extern Pool D_0027E978[];

extern int rand(void);
extern void func_0138E0(Ram *ram, float *rate_x, float *rate_z, float *goal, float *spring);
extern int func_014B50(Ram *ram, float distance, float height, float cosine);
extern Player *func_01ACB0(void);
extern int func_01AE08(void *zone);
extern int func_01AE28(int kind, int mode, Vec3 *position, Vec3 *direction, Ram *ram, float damage, float raise);
extern int func_0288B8(void);
extern int func_030678(float amount, Config *config, Ram *ram, float *settings, int flags);
extern int func_031438(Config *config, Ram *ram, float *settings, void *path, unsigned char *turns, int flags);
extern void func_07B090(Ram *ram, int amount);
extern void func_0845F8(Ram *ram, int notify);
extern float func_084A18(Ram *ram);
extern int func_084A40(Ram *ram, int mode);
extern void func_09D190(Pool *pool, Work *node, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_09D778(Pool *pool, unsigned int handle);
extern void func_1994C0(Ram *ram, Config *config, int group, void *zone, int slot, void *home, int parent);
extern int func_1C10C8(Ram *ram);
extern void func_1C1258(Ram *ram, int old_state, int state);
extern void func_1C17B0(Ram *ram);
extern void func_1C1A48(Ram *ram);
extern void func_1C1C80(Ram *ram);
extern int func_1C1E88(Ram *ram);
extern void func_1C1FA0(Ram *ram);
extern void func_1C2460(Ram *ram);
extern int func_20A480(float *goal, Ram *ram, unsigned char *step, Steps steps, float time);

static inline float GetTuning(int column)
{
    return D_00263A80.values[D_00264470 - 1][func_0288B8()][column];
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int BuildFlags(Ram *ram)
{
    Part *part = &ram->model->parts[ram->part];
    unsigned int keep = ram->flags & 0x1420;
    unsigned int plain = keep | 1;
    unsigned int flags = keep | 0x81;

    if (part->collision == 0) {
        flags = plain;
    }
    if (part->trigger != 0) {
        flags |= 0x100;
    }
    if (part->sensor != 0) {
        flags |= 0x200;
    }
    if (ram->model->kind == 1) {
        flags |= 0x800;
    }
    if ((ram->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline void Insert(Work *node, int pool, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Release(&D_0027E978[node->pool], &node->handle);
    node->pool = pool;
    func_09D190(&D_0027E978[pool], node, low, high, flags);
}

static inline void Refile(Work *node)
{
    Vec3 low;
    Vec3 high;
    Ram *owner = node->owner;

    Add(&low, &node->low, &owner->position);
    Add(&high, &node->high, &owner->position);
    Insert(node, node->next_pool, &low, &high, BuildFlags(owner) | node->extra);
}

static inline void SetState(Ram *ram, int state)
{
    func_1C1258(ram, ram->state, state);
}

static inline float DistanceToPlayer(const Vec3 *a)
{
    Player *player = func_01ACB0();
    float x = a->x - player->position.x;
    float z = a->z - player->position.z;

    return x * x + z * z;
}

static inline int IsAlarmed(Ram *ram)
{
    return (unsigned char)func_01AE08(ram->config->alarm_zone);
}

void func_1BFD00(Ram *ram)
{
    Work *work = ram->work;
    Config *config = ram->config;

    ram->timer -= 1.0f;
    work->cooldown--;
    switch (ram->state) {
    case 1: {
        int arrived = func_031438(config, ram, D_002716A8, config->path, &work->turns, 0x40);

        if (func_1C1E88(ram)) {
            SetState(ram, 11);
        } else if (arrived || (config->guards && DistanceToPlayer(&ram->position) <= 16.0f)) {
            int next = func_1C10C8(ram);

            SetState(ram, next != 8 ? next : 9);
        }
        Refile(work);
        break;
    }
    case 3:
        if (IsAlarmed(ram)) {
            SetState(ram, 7);
        }
        if (ram->timer <= 0.0f) {
            if (RandomUnit() <= 0.5f) {
                SetState(ram, 5);
            } else {
                SetState(ram, 4);
            }
        }
        break;
    case 4:
        if (IsAlarmed(ram)) {
            SetState(ram, 7);
        } else if (func_084A40(ram, 0)) {
            SetState(ram, 3);
        }
        break;
    case 5:
        func_1C1A48(ram);
        break;
    case 6:
        func_1C1C80(ram);
        break;
    case 7:
        if (func_084A40(ram, 0)) {
            SetState(ram, func_1C10C8(ram));
        }
        break;
    case 8: {
        unsigned char lost = func_01AE08(ram->config->home_zone) ^ 1;

        if (lost) {
            if (config->slot != 0) {
                SetState(ram, 17);
            } else {
                SetState(ram, 3);
            }
        } else if (func_084A40(ram, 0)) {
            SetState(ram, 9);
        }
        break;
    }
    case 9:
        func_1C1FA0(ram);
        break;
    case 10:
        func_1C2460(ram);
        break;
    case 11:
        if (func_084A40(ram, 0)) {
            SetState(ram, func_1C10C8(ram));
        }
        break;
    case 12:
    case 13:
    case 14:
        func_1C17B0(ram);
        break;
    case 15: {
        float time = func_084A18(ram);

        if (time >= 0.46666667f && time < 0.53333336f) {
            if (func_014B50(ram, 0.9f, 3.0f, 0.8660254f)) {
                float damage = GetTuning(1);

                func_01AE28(2, 1, &ram->position, 0, ram, damage, 0.0f);
            }
        }
        if (func_084A40(ram, 0)) {
            func_1C1258(ram, 0xFF, func_1C10C8(ram));
        }
        break;
    }
    case 16:
        if (func_084A40(ram, 0)) {
            func_1994C0(ram, config, config->group, config->alarm_zone, config->slot, config->home_zone, config->parent);
            ram->flags |= 0x20000;
            func_0845F8(ram, 0);
        }
        break;
    case 17:
        if (IsAlarmed(ram)) {
            SetState(ram, 7);
        } else {
            int moved = func_030678(D_002574C0, config, ram, D_00271708, 0);

            Refile(work);
            if (!moved) {
                SetState(ram, 18);
            }
        }
        break;
    case 18:
        if (IsAlarmed(ram)) {
            SetState(ram, 7);
        }
        break;
    case 19:
        func_0138E0(ram, &config->rate_x, &config->rate_z, work->goal, D_00271668);
        if (func_084A40(ram, 0)) {
            SetState(ram, func_1C10C8(ram));
        }
        break;
    case 20: {
        Steps steps = D_00271738;

        if (func_20A480(work->goal, ram, &ram->step, steps, 0.75f)) {
            SetState(ram, 21);
        }
        break;
    }
    case 21:
        func_07B090(ram, D_00259018);
        break;
    }
}
