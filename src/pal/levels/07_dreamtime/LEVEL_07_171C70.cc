/* RAC5 role
 * Symbol: func_171C70
 * Name: ElectroSoldier02::update
 * Kind: recovered
 * Subsystem: Moby / Enemy
 * Confidence: high
 * Behavior: Runs one frame of the state machine of an electro soldier. It
 *   registers with the group of its spawner, patrols its path, turns toward
 *   the hero or a chosen target, shoots, chases and strikes at close range,
 *   returns home, plays the hit and death states, and in the thrown state
 *   flies in an arc until it lands and joins the fight. When it dies it leaves
 *   its group slot and either starts a respawn or removes itself.
 * Evidence: The class name comes from the callback table. func_173170
 *   changes the state, func_173420 picks the next target state, func_173768
 *   fires the beam, func_01AB70 deals the close-range damage with an amount
 *   from D_0022EB00, and func_1751A8 claims the group slot. The meaning of the
 *   state numbers is inferred.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x172FA8
 */

/* LEVEL_07.REL:0x172FA8 */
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
    Obj *obj;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
} Member;

typedef struct {
    Member members[12];
    char pad_150[8];
    unsigned char active;
} Group;

typedef struct {
    char pad_00[0x58];
    Group *group;
} Spawner;

typedef struct {
    float x;
    float z;
    float turn;
    float turn_rate;
    char pad_10[0x1C];
    Spawner *spawner;
    char pad_30[8];
    Obj *respawner;
    char pad_3C[5];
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
    Vec3 velocity;
    float time;
    unsigned char slot;
    unsigned char home_state;
    unsigned char last_state;
    unsigned char respawn_slot;
} Data;

struct Obj {
    Vec3 right;
    char pad_0C[4];
    Vec3 up;
    char pad_1C[4];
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
} LevelTuning;

extern "C" {
extern float D_00222540;
extern int D_00224060[];
extern LevelTuning D_0022EB00[];
extern int D_0022F4F0;
extern float D_00235950[];
extern float D_00235980[];
extern float D_0023598C[];
extern float D_002359B0[];
extern Pool D_00244FF8[];
extern float D_003AB6C0;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern float func_013708(Obj *obj, float *turn, float *turn_rate, float *k);
extern float func_013768(Obj *obj, float *turn, float *turn_rate, Vec3 *target, float *k);
extern int func_014A40(Vec3 *position, Vec3 *velocity, int flags, int mode, float radius, float margin);
extern int func_014AB8(Vec3 *position, float *height, int flags, float reach);
extern int func_014DB8(Obj *obj, float reach, float range, float facing);
extern Vec3 *func_01AA20(void);
extern int func_01AB70(int event, int kind, float amount, Vec3 *position, Vec3 *direction, Obj *source, float lift);
extern int func_0285F0(void);
extern int func_0301A0(float amount, Config *config, Obj *obj, float *k, unsigned int flags);
extern void func_075478(Obj *obj, float *a, int *b);
extern void func_07E7F0(Obj *obj, int notify);
extern float func_07EC10(Obj *obj);
extern int func_07EC38(Obj *obj, int flag);
extern void func_07EE90(Obj *obj, unsigned int animation, float blend, int c, int d, float start);
extern void func_173170(Obj *obj, unsigned char state);
extern int func_1733E8(Obj *obj);
extern unsigned char func_173420(Obj *obj);
extern void func_173768(Obj *obj, Vec3 *target, void *owner);
extern int func_173A10(Obj *obj);
extern unsigned char func_173D58(Obj *obj, Vec3 *origin);
extern int func_1751A8(Spawner *spawner, Obj *obj, Config *config, float a, float b);
extern void func_177AE0(Obj *respawner, unsigned int slot);
void func_171C70(Obj *obj);
}

static inline float GetAmount(int column)
{
    return D_0022EB00[D_0022F4F0 - 1].second[func_0285F0()][column];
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

static inline void Launch(Vec3 *velocity, const Vec3 *direction, float speed, float lift)
{
    velocity->x = direction->x * speed;
    velocity->z = direction->z * speed;
    velocity->y = lift;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Normalize(Vec3 *v)
{
    float squared = LengthSq(v);

    if (squared < 2.3841858e-07f) {
        return;
    }
    Scale(v, 1.0f / sqrtf(squared));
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
        Cell *cell = &D_00244FF8[b->pool].cells[b->handle];

        cell->flags = flags;
    }
}

static inline void AddCellFlags(Bounds *b, unsigned int flags)
{
    if (b->handle != 0xFFFF) {
        Cell *cell = &D_00244FF8[b->pool].cells[b->handle];

        cell->flags |= flags;
    }
}

static inline void RemoveCellFlags(Bounds *b, unsigned int flags)
{
    if (b->handle != 0xFFFF) {
        Cell *cell = &D_00244FF8[b->pool].cells[b->handle];

        cell->flags &= ~flags;
    }
}

static inline void ShootAt(Obj *obj, Data *data, const Vec3 *target)
{
    Vec3 position;
    Vec3 aim;

    Copy(&position, target);
    Copy(&aim, &position);
    func_173768(obj, &aim, data);
}

static inline void Brake(Vec3 *velocity)
{
    float drag = D_003AB6C0;

    velocity->x *= drag;
    velocity->z *= drag;
}

static inline void LeaveGroup(const Config *config, unsigned char *slot)
{
    if (*slot != 0xFF) {
        Group *group = config->spawner->group;
        Member *member = &group->members[*slot];

        if (member->flags & 1) {
            group->active--;
        }
        memset(member, 0, sizeof(Member));
        *slot = 0xFF;
    }
}

static inline void Move(Obj *obj)
{
    if (obj->model->hooks->move) {
        obj->model->hooks->move(obj);
    }
}

void func_171C70(Obj *obj)
{
    Data *data = obj->data;
    Config *config = obj->config;

    data->time += (1.0f / 25.0f);
    switch (obj->state) {
    case 1:
        func_173170(obj, 5);
        data->home_state = 5;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1751A8(config->spawner, obj, config, 0.75f, 1.0f);
        break;
    case 0:
        func_173170(obj, 4);
        data->home_state = 4;
        data->home_x = obj->position.x;
        data->home_z = obj->position.z;
        data->slot = func_1751A8(config->spawner, obj, config, 0.75f, 1.0f);
        break;
    case 2:
        func_173170(obj, 13);
        data->home_state = 4;
        obj->flags |= 0x410;
        break;
    case 4:
        if (func_1733E8(obj)) {
            func_173170(obj, 6);
        }
        break;
    case 5:
        if (func_1733E8(obj)) {
            func_173170(obj, 6);
            break;
        }
        if (obj->phase == 0) {
            if (func_0301A0(D_00222540, config, obj, D_00235950, 0) != 1) {
                obj->phase = 1;
                func_07EE90(obj, RandBit() ? 5 : 6, 0.125f, 0, 1, 0.0f);
            }
            Move(obj);
        } else if (obj->phase == 1) {
            if (func_07EC38(obj, 0)) {
                obj->phase = 2;
                func_07EE90(obj, 4, 0.125f, 0, 1, 0.0f);
                obj->timer = RandRange(0.0f, 6.0f);
            }
        } else if (obj->phase == 2) {
            obj->timer -= (1.0f / 25.0f);
            if (obj->timer <= 0.0f) {
                func_173A10(obj);
                func_07EE90(obj, 12, 0.125f, 0, 1, 0.0f);
                obj->phase = 0;
            }
        }
        break;
    case 6:
        func_013708(obj, &config->turn, &config->turn_rate, D_0023598C);
        if (func_07EC38(obj, 0)) {
            func_173170(obj, func_173420(obj));
        }
        break;
    case 7:
        if (obj->phase == 0) {
            if (func_013768(obj, &config->turn, &config->turn_rate, &data->target->position, D_0023598C) >= 0.96f) {
                func_07EE90(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_07EC10(obj) >= 0.43333f) {
                obj->phase = 2;
                func_07EE90(obj, 10, 0.25f, 0, 1, 0.0f);
                SetCellFlags(&data->bounds, GridFlags(obj) | 8);
                ShootAt(obj, data, &data->target->position);
                SetCellFlags(&data->bounds, GridFlags(obj) | 0x10);
            }
        }
        if (obj->phase == 2) {
            if (func_07EC38(obj, 0)) {
                unsigned char next = func_173420(obj);

                if (next == 7) {
                    obj->state = 3;
                }
                func_173170(obj, next);
            }
        }
        break;
    case 8: {
        Vec3 offset;

        if (!func_1733E8(obj)) {
            func_173170(obj, 10);
            break;
        }
        Sub(&offset, func_01AA20(), &obj->position);
        if (LengthSq(&offset) <= 9.0f) {
            func_173170(obj, 9);
            break;
        }
        if (obj->phase == 0) {
            if (func_013708(obj, &config->turn, &config->turn_rate, D_0023598C) >= 0.96f) {
                func_07EE90(obj, 11, 0.125f, 0, 1, 0.0f);
                obj->phase = 1;
            }
        } else if (obj->phase == 1) {
            if (func_07EC10(obj) >= 0.43333f) {
                obj->phase = 2;
                obj->timer = 0.0f;
                SetCellFlags(&data->bounds, GridFlags(obj) | 8);
                ShootAt(obj, data, func_01AA20());
                SetCellFlags(&data->bounds, GridFlags(obj) | 0x10);
            }
        }
        if (obj->phase == 2) {
            if (func_07EC38(obj, 0)) {
                obj->timer += (1.0f / 25.0f);
                if (obj->timer >= 1.0f) {
                    func_07EE90(obj, 10, 0.25f, 0, 1, 0.0f);
                    obj->phase = 3;
                    func_173A10(obj);
                }
            }
        } else if (obj->phase == 3) {
            if (func_0301A0(D_00222540, config, obj, D_00235980, 0x40) == 0) {
                if (config->blocked || func_173D58(obj, &obj->position)) {
                    obj->phase = 0;
                    func_07EE90(obj, 10, 0.125f, 0, 1, 0.0f);
                } else {
                    func_173A10(obj);
                }
            }
            if (config->moving) {
                if (config->on_ground) {
                    func_014AB8(&obj->position, 0, 1, 2.0f);
                }
            }
            Move(obj);
        }
        break;
    }
    case 9:
        if (!func_1733E8(obj)) {
            func_173170(obj, 10);
            break;
        }
        if (obj->phase == 0) {
            if (DistanceSq(func_01AA20(), &obj->position) > 9.0f) {
                func_173170(obj, 8);
                break;
            }
            if (func_013708(obj, &config->turn, &config->turn_rate, D_0023598C) >= 0.96f) {
                obj->phase = 1;
                func_07EE90(obj, 9, 0.125f, 0, 1, 0.0f);
            }
        } else {
            if (func_07EC10(obj) >= 0.43333f) {
                if (func_014DB8(obj, 0.3f, 9.0f, 0.96f)) {
                    func_01AB70(2, 1, GetAmount(2), &obj->position, &obj->direction, obj, 1.0f);
                }
            }
            if (func_07EC38(obj, 0)) {
                if (DistanceSq(func_01AA20(), &obj->position) > 9.0f) {
                    func_173170(obj, 8);
                } else {
                    func_07EE90(obj, 10, 0.125f, 0, 1, 0.0f);
                    obj->phase = 0;
                }
            }
        }
        break;
    case 10:
        if (obj->phase == 0) {
            if (func_07EC38(obj, 0)) {
                obj->phase = 1;
                config->x = data->home_x;
                config->z = data->home_z;
                func_07EE90(obj, 10, 0.125f, 0, 1, 0.0f);
            }
        } else if (obj->phase == 1) {
            if (func_0301A0(D_00222540, config, obj, D_00235980, 1) == 0) {
                func_173170(obj, data->home_state);
            }
            Move(obj);
        }
        break;
    case 11:
        if (func_07EC38(obj, 0)) {
            func_173170(obj, data->last_state);
        }
        break;
    case 12:
        if (func_07EC38(obj, 0)) {
            if (IsZero(obj->timer)) {
                obj->flags |= 0x40;
                func_075478(obj, D_002359B0, D_00224060);
            }
            obj->timer += (0.11111111f * STEP);
            if (obj->timer >= 1.0f) {
                if (config->respawner != 0) {
                    LeaveGroup(config, &data->slot);
                    func_177AE0(config->respawner, data->respawn_slot);
                } else {
                    func_07E7F0(obj, 1);
                }
            } else {
                obj->color |= (int)(obj->timer * 255.0f) << 24;
            }
        }
        break;
    case 13:
        if (obj->phase == 0) {
            func_07EE90(obj, 13, 0.125f, 0, 1, 0.0f);
            Launch(&data->velocity, &obj->direction, 0.5f, 0.25f);
            Scale(&data->velocity, (0.5f * STEP));
            Normalize(&obj->direction);
            Normalize(&obj->right);
            Normalize(&obj->up);
            obj->flags &= ~0x400;
            obj->phase = 1;
        } else if (obj->phase == 1) {
            Brake(&data->velocity);
            AddCellFlags(&data->bounds, 8);
            func_014A40(&obj->position, &data->velocity, 0x38, 0, __builtin_fabsf(data->velocity.y) + 0.1f + (0.020000001f * STEP * STEP), (0.020000001f * STEP * STEP));
            RemoveCellFlags(&data->bounds, 8);
            if (func_07EC38(obj, 0)) {
                obj->phase = 2;
                func_07EE90(obj, 14, 0.125f, 0, 1, 0.0f);
            }
        } else if (obj->phase == 2) {
            Brake(&data->velocity);
            AddCellFlags(&data->bounds, 8);
            if (func_014A40(&obj->position, &data->velocity, 0x38, 0, __builtin_fabsf(data->velocity.y) + 0.1f + (0.020000001f * STEP * STEP), (0.020000001f * STEP * STEP))) {
                obj->phase = 3;
                func_07EE90(obj, 15, 0.125f, 0, 1, 0.0f);
            }
            RemoveCellFlags(&data->bounds, 8);
        } else if (obj->phase == 3) {
            Move(obj);
            data->slot = func_1751A8(config->spawner, obj, config, 0.75f, 1.0f);
            data->home_x = obj->position.x;
            data->home_z = obj->position.z;
            if (func_1733E8(obj)) {
                func_173170(obj, func_173420(obj));
            } else {
                func_173170(obj, 5);
            }
        }
        break;
    }
}
