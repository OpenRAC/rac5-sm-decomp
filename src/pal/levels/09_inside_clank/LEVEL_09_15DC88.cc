/* RAC5 role
 * Symbol: func_15DC88
 * Name: ElectroSoldier01::update
 * Kind: recovered
 * Subsystem: Enemies / Electro soldier
 * Confidence: high
 * Behavior: Per-frame update of the electro soldier. It adds a thirtieth of
 *   a second to the clock of its state data and runs the handler of the state
 *   byte: join the group, wait or patrol, turn to the player, shoot at a
 *   target from a distance, walk closer and shoot at the player, strike in
 *   close range, return to the start point, react to a hit and die. Handlers
 *   play animations, move along a path and change the state through
 *   func_15EC30; the last state fades the object in color alpha and then
 *   removes it.
 * Evidence: The class callback table names this function as the update slot
 *   of ElectroSoldier01. func_013708 and func_013768 turn the object,
 *   func_02ECC8 moves it, func_15F220 fires the beam, func_1607E0 takes a slot
 *   of the group and func_079550 reports the end of an animation. The
 *   multiplayer variant ElectroSoldierMP::update at LEVEL_18:0x143EA8 has the
 *   same handlers. The meaning of the bits 8 and 0x10 written to the grid cell
 *   around a shot is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x15EFB8
 */

/* LEVEL_09.REL:0x15EFB8 */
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
    char pad_00[0x15A];
    unsigned char pending;
} Group;

typedef struct {
    char pad_00[0x58];
    Group *group;
} Owner;

typedef struct {
    float x;
    float z;
    float turn;
    float turn_rate;
    char pad_10[0x1C];
    Owner *owner;
    int visible;
    char pad_34[9];
    unsigned char on_path;
    unsigned char on_ground;
} Config;

typedef struct {
    Bounds bounds;
    float home_x;
    float home_z;
    char pad_2C[4];
    Obj *target;
    float time;
    unsigned char slot;
    unsigned char home_state;
    unsigned char last_state;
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
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
};

typedef struct {
    float first[2][4];
    float second[2][4];
} Amounts;

extern "C" {
extern Pool D_00216E78[];
extern int D_002043F0;
extern Amounts D_00203A00[];
extern const float D_001F7440;
extern float D_002096A8[];
extern float D_002096D8[];
extern float D_002096E4[];
extern float D_00209708[];
extern int D_001F8F60[];

extern int rand(void);

extern float func_013708(Obj *obj, float *turn, float *turn_rate, float *k);
extern float func_013768(Obj *obj, float *turn, float *turn_rate, Vec3 *target, float *k);
extern int func_014520(Vec3 *position, float *height, int flags, float reach);
extern int func_014820(Obj *obj, float height, float limit, float threshold);
extern int func_0198A0(int event, int kind, float amount, Vec3 *position, Vec3 *direction, Obj *source, float lift);
extern Vec3 *func_019740(void);
extern int func_027298(void);
extern int func_02ECC8(float amount, Config *config, Obj *obj, float *k, unsigned int flags);
extern void func_06FD90(Obj *obj, float *a, int *b);
extern void func_079108(Obj *obj, int notify);
extern float func_079528(Obj *obj);
extern int func_079550(Obj *obj, int flag);
extern void func_0797A8(Obj *obj, unsigned int animation, float blend, int c, int d, float start);
extern void func_15EC30(Obj *obj, unsigned char state);
extern int func_15EEC0(Obj *obj);
extern unsigned char func_15EF08(Obj *obj);
extern void func_15F220(Obj *obj, Vec3 *target, void *owner);
extern int func_15F4C8(Obj *obj);
extern int func_1607E0(Owner *owner, Obj *obj, Config *config, float a, float b);
void func_15DC88(Obj *obj);
}

static inline float Amount(int column)
{
    return D_00203A00[D_002043F0 - 1].second[func_027298()][column];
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
    if (((unsigned int)o->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void SetCellFlags(Bounds *b, unsigned int flags)
{
    if (b->handle != 0xFFFF) {
        Cell *cell = &D_00216E78[b->pool].cells[b->handle];

        cell->flags = flags;
    }
}

static inline void ShootAtTarget(Obj *obj, Data *data)
{
    Vec3 position;
    Vec3 aim;

    SetCellFlags(&data->bounds, GridFlags(obj) | 8);
    Copy(&position, &data->target->position);
    Copy(&aim, &position);
    func_15F220(obj, &aim, data);
    SetCellFlags(&data->bounds, GridFlags(obj) | 0x10);
}

static inline void ShootAtPlayer(Obj *obj, Data *data)
{
    Vec3 position;
    Vec3 aim;

    SetCellFlags(&data->bounds, GridFlags(obj) | 8);
    Copy(&position, func_019740());
    Copy(&aim, &position);
    func_15F220(obj, &aim, data);
    SetCellFlags(&data->bounds, GridFlags(obj) | 0x10);
}

static inline void Move(Obj *obj)
{
    if (obj->model->hooks->move) {
        obj->model->hooks->move(obj);
    }
}

void func_15DC88(Obj *obj)
{
    Data *data = obj->data;
    Config *config = obj->config;

    data->time += (1.0f / 25.0f);
    switch (obj->state) {
    case 1:
        func_15EC30(obj, 5);
        data->home_state = 5;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1607E0(config->owner, obj, config, 0.75f, 1.0f);
        break;
    case 0:
        func_15EC30(obj, 4);
        data->home_state = 4;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1607E0(config->owner, obj, config, 0.75f, 1.0f);
        break;
    case 2:
        data->home_state = 4;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        func_0797A8(obj, 12, 0.125f, 0, 1, 0.0f);
        if (config->visible == 0) {
            obj->flags |= 0x10;
        }
        func_15EC30(obj, 13);
        break;
    case 4:
        if (func_15EEC0(obj)) {
            func_15EC30(obj, 6);
        }
        break;
    case 5:
        if (func_15EEC0(obj)) {
            func_15EC30(obj, 6);
            break;
        }
        if (obj->phase == 0) {
            if (func_02ECC8(D_001F7440, config, obj, D_002096A8, 0) != 1) {
                obj->phase = 1;
                func_0797A8(obj, RandBit() ? 5 : 6, 0.125f, 0, 1, 0.0f);
            }
            Move(obj);
        } else if (obj->phase == 1) {
            if (func_079550(obj, 0)) {
                obj->phase = 2;
                func_0797A8(obj, 4, 0.125f, 0, 1, 0.0f);
                obj->timer = RandRange(0.0f, 6.0f);
            }
        } else if (obj->phase == 2) {
            obj->timer -= (1.0f / 25.0f);
            if (obj->timer <= 0.0f) {
                func_15F4C8(obj);
                func_0797A8(obj, 12, 0.125f, 0, 1, 0.0f);
                obj->phase = 0;
            }
        }
        break;
    case 6:
        func_013708(obj, &config->turn, &config->turn_rate, D_002096E4);
        if (func_079550(obj, 0)) {
            func_15EC30(obj, func_15EF08(obj));
        } else {
            Move(obj);
        }
        break;
    case 7:
        if (obj->phase == 0) {
            if (func_013768(obj, &config->turn, &config->turn_rate, &data->target->position, D_002096E4) >= 0.96f) {
                func_0797A8(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_079528(obj) >= 0.5f) {
                obj->phase = 2;
                func_0797A8(obj, 10, 0.25f, 0, 1, 0.0f);
                ShootAtTarget(obj, data);
            }
        }
        if (obj->phase == 2) {
            if (func_079550(obj, 0)) {
                unsigned char next = func_15EF08(obj);

                if (next == 7) {
                    obj->state = 3;
                }
                func_15EC30(obj, next);
            }
        }
        break;
    case 8: {
        Vec3 offset;

        if (!func_15EEC0(obj)) {
            func_15EC30(obj, 10);
            break;
        }
        Sub(&offset, func_019740(), &obj->position);
        if (LengthSq(&offset) <= 9.0f) {
            func_15EC30(obj, 9);
            break;
        }
        if (obj->phase == 0) {
            if (func_013708(obj, &config->turn, &config->turn_rate, D_002096E4) >= 0.96f) {
                func_0797A8(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_079528(obj) >= 0.5f) {
                obj->phase = 2;
                obj->timer = 0.0f;
                ShootAtPlayer(obj, data);
            }
        } else if (obj->phase == 2) {
            if (func_079550(obj, 0)) {
                obj->timer += (1.0f / 25.0f);
                if (obj->timer >= 1.0f) {
                    func_0797A8(obj, 10, 0.25f, 0, 1, 0.0f);
                    obj->phase = 3;
                    func_15F4C8(obj);
                }
            }
        } else if (obj->phase == 3) {
            int result = func_02ECC8(D_001F7440, config, obj, D_002096D8, 0);

            if (result == 0 || result == 2) {
                obj->phase = 0;
                func_0797A8(obj, 10, 0.125f, 0, 1, 0.0f);
            }
            if (config->on_path) {
                if (config->on_ground) {
                    func_014520(&obj->position, 0, 1, 2.0f);
                }
            }
            Move(obj);
        }
        break;
    }
    case 9:
        if (!func_15EEC0(obj)) {
            func_15EC30(obj, 10);
            break;
        }
        if (obj->phase == 0) {
            if (DistanceSq(func_019740(), &obj->position) > 9.0f) {
                func_15EC30(obj, 8);
                break;
            }
            if (func_013708(obj, &config->turn, &config->turn_rate, D_002096E4) >= 0.96f) {
                obj->phase = 1;
                func_0797A8(obj, 9, 0.125f, 0, 1, 0.0f);
            }
        } else {
            if (func_079528(obj) >= 0.43333f) {
                if (func_014820(obj, 0.3f, 9.0f, 0.96f)) {
                    func_0198A0(2, 1, Amount(2), &obj->position, &obj->direction, obj, 1.0f);
                }
            }
            if (func_079550(obj, 0)) {
                if (DistanceSq(func_019740(), &obj->position) > 9.0f) {
                    func_15EC30(obj, 8);
                } else {
                    func_0797A8(obj, 10, 0.125f, 0, 1, 0.0f);
                    obj->phase = 0;
                }
            }
        }
        break;
    case 10:
        if (func_15EEC0(obj)) {
            func_15EC30(obj, func_15EF08(obj));
            break;
        }
        if (obj->phase == 0) {
            if (func_079550(obj, 0)) {
                obj->phase = 1;
                config->x = data->home_x;
                config->z = data->home_z;
                func_0797A8(obj, 10, 0.125f, 0, 1, 0.0f);
            }
        } else if (obj->phase == 1) {
            if (func_02ECC8(D_001F7440, config, obj, D_002096D8, 1) == 0) {
                func_15EC30(obj, data->home_state);
            }
            Move(obj);
        }
        break;
    case 11:
        if (obj->phase == 1) {
            config->owner->group->pending = 0;
        } else {
            obj->phase++;
        }
        if (func_079550(obj, 0)) {
            func_15EC30(obj, data->last_state);
        }
        break;
    case 12:
        if (obj->phase == 1) {
            config->owner->group->pending = 0;
        } else {
            obj->phase++;
        }
        if (func_079550(obj, 0)) {
            if (IsZero(obj->timer)) {
                obj->flags |= 0x40;
                func_06FD90(obj, D_00209708, D_001F8F60);
            }
            obj->timer += (0.11111111f * STEP);
            if (obj->timer >= 1.0f) {
                func_079108(obj, 1);
            } else {
                obj->color |= (int)(obj->timer * 255.0f) << 24;
            }
        }
        break;
    case 13:
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        if (func_02ECC8(D_001F7440, config, obj, D_002096D8, 1) == 0) {
            data->slot = func_1607E0(config->owner, obj, config, 0.75f, 1.0f);
            obj->flags &= ~0x400;
            func_15EC30(obj, 6);
        }
        break;
    }
}
