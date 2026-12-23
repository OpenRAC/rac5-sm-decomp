/* RAC5 role
 * Symbol: func_198C78
 * Name: UpdateHappyRam
 * Kind: descriptive
 * Subsystem: Moby classes / HappyRam
 * Confidence: high
 * Behavior: Per-frame update of the HappyRam actor. It runs the step of the
 *   current state: waits, wanders along its path and files its collision box
 *   again, turns to the player, strikes the player at one moment of an
 *   animation, reacts to a push, respawns or fades out. Each step may choose
 *   the next state and hand it to func_199AB0.
 * Evidence: The class table names this method HappyRam::update. func_199AB0
 *   is the accepted state change of this class, func_19A0A0 returns the state
 *   that fits the distance to the player, func_01AE28 applies damage near a
 *   position and func_09D190 adds a box to the pools at D_0027E978. The names
 *   of the states are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x198C78; one complete USA placement
 */

/* LEVEL_08.REL:0x198C78 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int solid;
    int option_10;
    int option_14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    unsigned char bytes[4];
} Reaction;

typedef struct {
    char pad00[0x19];
    unsigned char state;
    char pad1A[2];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Group;

typedef struct {
    char pad00[8];
    float turn;
    float turn_rate;
    char pad10[0x1C];
    Group *group;
    int area;
    int option_34;
    int option_38;
    void *parent;
} Drive;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char grid;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short extra_flags;
    char effect[0x22];
    unsigned char slot;
} Proxy;

struct Object {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char state;
    unsigned char progress;
    char pad47[0xD];
    Drive *drive;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float countdown;
};

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    char pad00[0x20];
    float values[1][4][4];
} Tuning;

extern float D_002574C0;
extern int D_00259018;
extern Tuning D_00263A80;
extern int D_00264470;
extern float D_0026D7F8[];
extern float D_0026D808[];
extern float D_0026D818[];
extern Reaction D_0026D848;
extern Grid D_0027E978[];

extern int rand(void);
extern float sqrtf(float x);
extern void func_0138E0(Object *object, float *turn, float *turn_rate, char *target, float *settings);
extern float func_013770(Object *object, float *turn, float *turn_rate, float *settings);
extern int func_014C70(Object *object, float height, float limit, float threshold);
extern Vec3 *func_01ACA0(void);
extern int func_01AE28(int kind, int amount, Vec4 *position, Vec4 *direction, Object *source, float value, float raise);
extern int func_0288B8(void);
extern int func_030678(float amount, Drive *drive, Object *object, float *settings, unsigned int flags);
extern void func_07B090(Object *object, int amount);
extern void func_0845F8(Object *object, int notify);
extern float func_084A18(Object *object);
extern int func_084A40(Object *object, int index);
extern void func_09D190(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_09D778(Grid *grid, unsigned int handle);
extern void func_199AB0(Object *object, int state, int next);
extern void func_199EA0(Object *object);
extern int func_19A0A0(Object *object);
extern void func_1C07C0(Object *object, Drive *drive, Group *group, int area, int option_34, int option_38, void *parent);
extern int func_20A480(char *effect, Object *object, unsigned char *progress, Reaction reaction, float time);

static __inline__ void SetState(Object *object, int next)
{
    func_199AB0(object, object->state, next);
}

static __inline__ int GetSlotState(Group *group, unsigned char index)
{
    Slot *slot = &group->slots[index];

    return slot->state;
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float GetTuning(int column)
{
    return D_00263A80.values[D_00264470 - 1][func_0288B8()][column];
}

static __inline__ void Add(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void FlatOffset(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = 0.0f;
    out->z = a->z - b->z;
}

static __inline__ float SetFlatLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->z * v->z;
    float old_length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    old_length = Sqrt(square);
    square = length / old_length;
    v->x = square * v->x;
    v->z = square * v->z;
    return old_length;
}

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Part *part = &object->model->parts[object->part];
    unsigned int common = object->flags & 0x1420;
    unsigned int plain = common | 1;
    unsigned int flags = common | 0x81;

    if (part->solid == 0)
        flags = plain;
    if (part->option_10 != 0)
        flags |= 0x100;
    if (part->option_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if (object->flags >> 3 & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Release(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void UpdateProxy(Proxy *proxy)
{
    Object *owner = proxy->owner;
    Vec4 low;
    Vec4 high;
    unsigned int flags;
    unsigned char grid;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    flags = ProxyFlags(owner) | proxy->extra_flags;
    grid = proxy->next_grid;
    Release(&D_0027E978[proxy->grid], &proxy->handle);
    proxy->grid = grid;
    func_09D190(&D_0027E978[grid], proxy, &low, &high, flags);
}

static __inline__ void DirectionToPlayer(Vec3 *out, Vec4 *position)
{
    FlatOffset(out, func_01ACA0(), position);
}

static __inline__ void FacePlayer(Object *object, Drive *drive)
{
    Vec3 offset;

    DirectionToPlayer(&offset, &object->position);
    if (SetFlatLength(&offset, 1.0f) > 1.5f) {
        SetState(object, 2);
    } else {
        func_013770(object, &drive->turn, &drive->turn_rate, D_0026D808);
        if (object->forward.x * offset.x + object->forward.z * offset.z >= 0.95f)
            SetState(object, 8);
    }
}

static __inline__ int StepReaction(Object *object, Proxy *proxy)
{
    Reaction reaction = D_0026D848;

    return func_20A480(proxy->effect, object, &object->progress, reaction, 0.4f);
}

void func_198C78(Object *object)
{
    Drive *drive = object->drive;
    Proxy *proxy = object->proxy;
    int next;

    switch (object->state) {
    case 2:
        next = func_19A0A0(object);
        if (next != 2) {
            SetState(object, next);
        } else {
            object->countdown -= 1.0f;
            if (object->countdown <= 0.0f) {
                if (Random() <= 0.5f)
                    SetState(object, 4);
                else
                    SetState(object, 3);
            }
        }
        break;
    case 3:
        next = func_19A0A0(object);
        if (next != 2)
            SetState(object, next);
        else if (func_084A40(object, 0))
            SetState(object, 2);
        break;
    case 6:
        if (func_084A40(object, 0))
            SetState(object, func_19A0A0(object));
        break;
    case 4:
        next = func_19A0A0(object);
        if (next != 2) {
            SetState(object, next);
        } else if (GetSlotState(drive->group, proxy->slot) == 1) {
            SetState(object, 5);
        } else {
            int result = func_030678(D_002574C0, drive, object, D_0026D818, 0);

            UpdateProxy(proxy);
            if (result != 1)
                SetState(object, 2);
        }
        break;
    case 5:
        func_199EA0(object);
        break;
    case 7:
        FacePlayer(object, drive);
        break;
    case 8: {
        float time = func_084A18(object);

        if (time >= 0.46666667f && time <= 0.53333336f) {
            if (func_014C70(object, 0.75f, 4.0f, 0.8660254f)) {
                float damage = GetTuning(0);

                func_01AE28(2, 1, &object->position, 0, object, damage, 0.0f);
            }
        }
        if (func_084A40(object, 0))
            func_199AB0(object, 0xFF, func_19A0A0(object));
        break;
    }
    case 9:
        func_0138E0(object, &drive->turn, &drive->turn_rate, proxy->effect, D_0026D7F8);
        if (func_084A40(object, 0))
            SetState(object, func_19A0A0(object));
        break;
    case 10:
        if (func_084A40(object, 0)) {
            func_1C07C0(object, drive, drive->group, drive->area, drive->option_34, drive->option_38, drive->parent);
            object->flags |= 0x20000;
            func_0845F8(object, 0);
        }
        break;
    case 11:
        if (StepReaction(object, proxy))
            SetState(object, 12);
        break;
    case 12:
        func_07B090(object, D_00259018);
        break;
    }
}
