/* RAC5 role
 * Symbol: func_143EA8
 * Name: ElectroSoldierMP::update
 * Kind: recovered
 * Subsystem: Multiplayer / Electro soldier
 * Confidence: high
 * Behavior: Per-frame update of the multiplayer electro soldier. It adds a
 *   thirtieth of a second to the timer of its state data and runs the handler
 *   of the state byte: enter the arena, look for a target, walk to it, turn
 *   and shoot, turn and strike, go back to the start point, and die. States
 *   start animations, ask func_1450D0 for a target and change through
 *   func_144E60; the last state fades the object out, frees its grid cell and
 *   its slot at the spawner.
 * Evidence: The class callback table names this function as the update slot
 *   of ElectroSoldierMP. func_013160 turns the object toward the target,
 *   func_02D2C8 moves it along a path, func_145428 launches a shot at a point
 *   and func_149858 starts the removal of a group slot. The names of the
 *   single states are not known.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x145178
 */

/* LEVEL_18.REL:0x145178 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x1C];
} Ent;

typedef struct {
    char pad_00[0x28];
    void (*move)(Obj *obj);
} ModelHooks;

typedef struct {
    char pad_00[4];
    Ent *ents;
    char pad_08[8];
    ModelHooks *hooks;
    char pad_14[0xC];
    int (*hit)(Obj *obj, float amount, int kind, int flags, Vec3 *position, Vec3 *direction, Obj *source);
    char pad_24[0x1B];
    unsigned char b3F;
} Model;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} Cell;

typedef struct {
    char pad_00[0x64];
    Cell *cells;
} Pool;

typedef struct {
    unsigned short handle;
    unsigned char type;
    unsigned char pool;
    Obj *owner;
    float low[3];
    float high[3];
    unsigned char next_pool;
    unsigned char pad_21;
    unsigned short flags;
} Bounds;

typedef struct {
    float x;
    float z;
    float turn;
    float turn_rate;
    char pad_10[0x1C];
    Obj *spawner;
    char pad_30[9];
    unsigned char moving;
    unsigned char on_ground;
    unsigned char blocked;
} Config;

typedef struct {
    Bounds bounds;
    float home_x;
    float home_z;
    char pad_2C[4];
    Obj *target;
    char pad_34[0xC];
    float time;
    unsigned char slot;
    unsigned char home_state;
    unsigned char last_state;
    unsigned char hit_done;
} Data;

struct Obj {
    char pad_00[0x20];
    Vec3 direction;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char type;
    unsigned char state;
    unsigned char phase;
    char pad_47[0xD];
    Config *config;
    Data *data;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
};

typedef struct {
    float value;
    float w4;
} Rate;

typedef struct {
    char pad_00[0x10];
    Rate rate[2];
} Weapon;

typedef struct {
    int id;
} CurrentLevel;

extern "C" {
extern Pool D_001DE778[];
extern CurrentLevel D_001D1A20;
extern Weapon D_001D0250[];
extern float D_001D48F8[];
extern float D_001D4928[];
extern float D_001D4934[];
extern float D_001D4958[];
extern int D_001C5610[];

extern int rand(void);

extern float func_013160(Obj *obj, float *turn, float *turn_rate, Vec3 *target, float *k);
extern int func_013A50(Vec3 *position, float *height, int flags, float reach);
extern int func_013D50(Obj *obj, Obj *target, float reach, float range, float facing);
extern int func_02D2C8(float amount, Config *config, Obj *obj, float *k, unsigned int flags);
extern void func_063998(Obj *obj, float *a, int *b);
extern float func_06F1F0(Obj *obj);
extern int func_06F218(Obj *obj, int flag);
extern void func_06F370(Obj *obj, unsigned int animation, float blend, int c, int d, float start);
extern void func_085D88(Pool *pool, unsigned int handle);
extern int func_143B98(Obj *obj);
extern void func_144E60(Obj *obj, int state);
extern int func_1450D0(Obj *obj);
extern int func_145128(Obj *obj);
extern void func_145428(Obj *obj, Vec3 *target, void *owner);
extern int func_1456B8(Obj *obj);
extern int func_1459B0(Obj *obj, Vec3 *origin);
extern void func_145C00(Obj *obj);
extern int func_1496F0(Obj *spawner, Obj *obj, Config *config, int (*target)(Obj *), void (*update)(Obj *), float a, float b);
extern void func_149858(Obj *spawner, int slot);
void func_143EA8(Obj *obj);
}

static inline float GetRate(int weapon, int mode)
{
    return D_001D0250[weapon - 16].rate[mode].value;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float LengthSq(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    Vec3 d;

    Sub(&d, a, b);
    return LengthSq(&d);
}

static inline float RandRange(float low, float high)
{
    float d = high - low;

    return low + d * ((float)rand() * 4.656613e-10f);
}

static inline int RandBit(void)
{
    return rand() >> 30;
}

static inline bool IsZero(float a)
{
    return __builtin_fabsf(a) <= 1.0e-5f;
}

static inline unsigned int GridFlags(Obj *o)
{
    Ent *ent = &o->model->ents[o->type];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int flags = base | 0x81;

    if (ent->w0C == 0) {
        flags = alt;
    }
    if (ent->w10 != 0) {
        flags |= 0x100;
    }
    if (ent->w14 != 0) {
        flags |= 0x200;
    }
    if (o->model->b3F == 1) {
        flags |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void SetCellFlags(Bounds *b, unsigned int flags)
{
    if (b->handle != 0xFFFF) {
        Cell *cell = &D_001DE778[b->pool].cells[b->handle];

        cell->flags = flags;
    }
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_085D88(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline void ShootAtTarget(Obj *obj, Data *data, bool copy_point)
{
    SetCellFlags(&data->bounds, GridFlags(obj) | 8);
    if (copy_point) {
        Vec3 position;
        Vec3 aim;

        Copy(&position, &data->target->position);
        Copy(&aim, &position);
        func_145428(obj, &aim, data);
    } else {
        func_145428(obj, &data->target->position, data);
    }
    SetCellFlags(&data->bounds, GridFlags(obj) | 0x10);
}

static inline void Move(Obj *obj)
{
    if (obj->model->hooks->move) {
        obj->model->hooks->move(obj);
    }
}

void func_143EA8(Obj *obj)
{
    Data *data = obj->data;
    Config *config = obj->config;

    data->time += (1.0f / 25.0f);
    switch (obj->state) {
    case 1:
        func_144E60(obj, 5);
        data->home_state = 5;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1496F0(config->spawner, obj, config, func_143B98, func_145C00, 0.75f, 1.0f);
        break;
    case 0:
        func_144E60(obj, 4);
        data->home_state = 4;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1496F0(config->spawner, obj, config, func_143B98, func_145C00, 0.75f, 1.0f);
        break;
    case 4:
        if (func_1450D0(obj)) {
            func_144E60(obj, 6);
        }
        break;
    case 5:
        if (func_1450D0(obj)) {
            func_144E60(obj, 6);
            break;
        }
        if (obj->phase == 0) {
            if (func_02D2C8(1.2f, config, obj, D_001D48F8, 0) != 1) {
                obj->phase = 1;
                func_06F370(obj, RandBit() ? 5 : 6, 0.125f, 0, 1, 0.0f);
            }
            Move(obj);
        } else if (obj->phase == 1) {
            if (func_06F218(obj, 0)) {
                obj->phase = 2;
                func_06F370(obj, 4, 0.125f, 0, 1, 0.0f);
                obj->timer = RandRange(0.0f, 6.0f);
            }
        } else if (obj->phase == 2) {
            obj->timer -= (1.0f / 25.0f);
            if (obj->timer <= 0.0f) {
                func_1456B8(obj);
                func_06F370(obj, 12, 0.125f, 0, 1, 0.0f);
                obj->phase = 0;
            }
        }
        break;
    case 6:
        func_013160(obj, &config->turn, &config->turn_rate, &data->target->position, D_001D4934);
        if (func_06F218(obj, 0)) {
            func_144E60(obj, func_145128(obj));
        }
        break;
    case 7:
        if (obj->phase == 0) {
            if (func_013160(obj, &config->turn, &config->turn_rate, &data->target->position, D_001D4934) >= 0.96f) {
                func_06F370(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_06F1F0(obj) >= 0.43333f) {
                obj->phase = 2;
                func_06F370(obj, 10, 0.25f, 0, 1, 0.0f);
                ShootAtTarget(obj, data, true);
            }
        }
        if (obj->phase == 2) {
            if (func_06F218(obj, 0)) {
                int next = func_145128(obj);

                if (next == 7) {
                    obj->state = 3;
                }
                func_144E60(obj, next);
            }
        }
        break;
    case 8: {
        Vec3 offset;

        if (!func_1450D0(obj)) {
            func_144E60(obj, 10);
            break;
        }
        Sub(&offset, &data->target->position, &obj->position);
        if (LengthSq(&offset) <= 9.0f) {
            func_144E60(obj, 9);
            break;
        }
        if (obj->phase == 0) {
            if (func_013160(obj, &config->turn, &config->turn_rate, &data->target->position, D_001D4934) >= 0.96f) {
                func_06F370(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_06F1F0(obj) >= 0.43333f) {
                obj->phase = 2;
                obj->timer = 0.0f;
                ShootAtTarget(obj, data, false);
            }
        }
        if (obj->phase == 2) {
            if (func_06F218(obj, 0)) {
                obj->timer += (1.0f / 25.0f);
                if (obj->timer >= 1.0f) {
                    func_06F370(obj, 10, 0.25f, 0, 1, 0.0f);
                    obj->phase = 3;
                    func_1456B8(obj);
                }
            }
        } else if (obj->phase == 3) {
            if (func_02D2C8(1.2f, config, obj, D_001D4928, 0x40) == 0) {
                if (config->blocked || func_1459B0(obj, &obj->position)) {
                    obj->phase = 0;
                    func_06F370(obj, 10, 0.125f, 0, 1, 0.0f);
                } else {
                    func_1456B8(obj);
                }
            }
            if (config->moving) {
                if (config->on_ground) {
                    func_013A50(&obj->position, 0, 1, 2.0f);
                }
            }
            Move(obj);
        }
        break;
    }
    case 9:
        if (!func_1450D0(obj)) {
            func_144E60(obj, 10);
            break;
        }
        if (obj->phase == 0) {
            if (DistanceSq(&data->target->position, &obj->position) > 9.0f) {
                func_144E60(obj, 8);
                break;
            }
            if (func_013160(obj, &config->turn, &config->turn_rate, &data->target->position, D_001D4934) >= 0.96f) {
                obj->phase = 1;
                func_06F370(obj, 9, 0.125f, 0, 1, 0.0f);
            }
        } else {
            if (data->hit_done == 0) {
                if (func_06F1F0(obj) >= 0.43333f) {
                    if (func_013D50(obj, data->target, 0.3f, 9.0f, 0.96f)) {
                        data->target->model->hit(data->target, GetRate(D_001D1A20.id, 1), 2, 1, &obj->position, &obj->direction, obj);
                        data->hit_done = 1;
                    }
                }
            }
            if (func_06F218(obj, 0)) {
                data->hit_done = 0;
                if (DistanceSq(&data->target->position, &obj->position) > 9.0f) {
                    func_144E60(obj, 8);
                } else {
                    func_06F370(obj, 10, 0.125f, 0, 1, 0.0f);
                    obj->phase = 0;
                }
            }
        }
        break;
    case 10:
        if (obj->phase == 0) {
            if (func_06F218(obj, 0)) {
                obj->phase = 1;
                config->x = data->home_x;
                config->z = data->home_z;
                func_06F370(obj, 10, 0.125f, 0, 1, 0.0f);
            }
        } else if (obj->phase == 1) {
            if (func_02D2C8(1.2f, config, obj, D_001D4928, 1) == 0) {
                func_144E60(obj, data->home_state);
            }
            Move(obj);
        }
        break;
    case 11:
        if (func_06F218(obj, 0)) {
            func_144E60(obj, data->last_state);
        }
        break;
    case 12:
        if (func_06F218(obj, 0)) {
            if (IsZero(obj->timer)) {
                obj->flags |= 0x40;
                func_063998(obj, D_001D4958, D_001C5610);
            }
            obj->timer += (0.11111111f * STEP);
            if (obj->timer >= 1.0f) {
                Release(&D_001DE778[data->bounds.pool], &data->bounds.handle);
                func_149858(config->spawner, data->slot);
            } else {
                obj->color |= (int)(obj->timer * 255.0f) << 24;
            }
        }
        break;
    }
}
