/* RAC5 role
 * Symbol: func_18CA70
 * Name: FarmerBot::update
 * Kind: descriptive
 * Subsystem: Moby classes / FarmerBot
 * Confidence: high
 * Behavior: Per-frame update of a farmer bot. When the player is closer than
 *   8 units it starts to run. State 5 follows the path and starts the thrown
 *   state when another bot of the group is within 1.5 units, 6 waits and then
 *   chooses at random between looking around and walking, 9 runs away and
 *   picks a new target when its slot is done or the move fails, 11 turns back
 *   to the first direction, 12 walks to a target, 13 flies and 14 ends the
 *   object with an effect. The running and walking states also move the entry
 *   of the bot in the collision grid.
 * Evidence: The class callback table names FarmerBot::update. func_18D860 is
 *   the accepted SetActorState of the same object, func_18D600 picks a point
 *   away from the player at D_002843D0, func_030678 and func_031438 move along
 *   a path, and func_09D778 and func_09D190 remove and add a grid entry with
 *   the same flags as LEVEL_08:0x18D418.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18DDB8
 */

/* LEVEL_08.REL:0x18DDB8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    char pad_00[0xC];
    int mesh_0C;
    int mesh_10;
    int mesh_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Object Object;

typedef struct {
    Object *object;
    char pad_04[0x15];
    unsigned char done;
    char pad_1A[2];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} Group;

typedef struct {
    float x, z;
    float speed_x, speed_z;
    char pad_10[0x1C];
    Group *group;
    void *path;
} Movement;

typedef struct {
    unsigned short grid_entry;
    char pad_02;
    unsigned char grid;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad_21;
    unsigned short grid_flags;
    Vec4 launch;
    char pad_34[0xC];
    Vec3 direction;
    float x, z;
    unsigned char run_time;
    unsigned char slot;
    unsigned char returns;
    unsigned char path_point;
} State;

struct Object {
    char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    Class *class_40;
    unsigned char variant;
    unsigned char state;
    char pad_46[0xE];
    Movement *movement;
    State *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    float step[3];
    float turn[3];
    float value_18;
    char pad_1C[0x14];
} PathSettings;

extern Object D_002843D0;
extern Grid D_0027E978[];
extern PathSettings D_0026C4F8;
extern PathSettings D_0026C528;
extern PathSettings D_0026C558;
extern PathSettings D_0026C588;
extern float D_002574C0;

extern int rand(void);
extern int func_03F438(Object *player);
extern void func_18D860(Object *object, unsigned char previous_state, unsigned char state);
extern int func_084A40(Object *object, int index);
extern int func_031438(Movement *movement, Object *object, PathSettings *settings, void *path, unsigned char *point, int flags);
extern void func_20A188(float speed, float spread, Vec4 *launch, Object *object, Vec4 *from, Vec4 *direction, Object *other);
extern void func_084C98(Object *object, unsigned int index, float blend, int a, int b, float start);
extern void func_18D600(float near, float far, float angle, Object *object);
extern int func_030678(float amount, Movement *movement, Object *object, PathSettings *settings, unsigned int flags);
extern void func_09D778(Grid *grid, unsigned int entry);
extern void func_09D190(Grid *grid, State *entry, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_0138E0(Object *object, float *speed_x, float *speed_z, Vec3 *target, float *settings);
extern int func_084DB0(Object *object);
extern void func_084AC8(Object *object, float time, unsigned int index);
extern int func_20A378(Vec4 *launch, Object *object, float height);
extern void func_0845F8(Object *object, int notify);
extern void func_0FB378(unsigned int index, Vec4 *position);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float DistanceSquared(const Vec4 *from, const Vec4 *to)
{
    float x = to->x - from->x;
    float y = to->y - from->y;
    float z = to->z - from->z;

    return x * x + y * y + z * z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ void SetState(Object *object, int state)
{
    func_18D860(object, object->state, state);
}

static __inline__ Slot *GetSlot(const Group *group, unsigned int index)
{
    return group->slots + index;
}

static __inline__ unsigned int GetGridFlags(const Object *owner)
{
    const Class *class = owner->class_40;
    const Variant *variant = &class->variants[owner->variant];
    unsigned int kept = owner->flags & 0x1420;
    unsigned int plain = kept | 1;
    unsigned int flags = kept | 0x81;

    if (variant->mesh_0C == 0)
        flags = plain;
    if (variant->mesh_10 != 0)
        flags |= 0x100;
    if (variant->mesh_14 != 0)
        flags |= 0x200;
    if (class->kind_3F == 1)
        flags |= 0x800;
    if ((owner->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Release(Grid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        func_09D778(grid, *entry);
        *entry = 0xFFFF;
    }
}

static __inline__ void UpdateGrid(State *data)
{
    Object *owner = data->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;
    unsigned int grid;

    Add(&low, &data->low, (Vec3 *)&owner->position);
    Add(&high, &data->high, (Vec3 *)&owner->position);
    flags = GetGridFlags(owner) | data->grid_flags;
    grid = data->next_grid;
    Release(&D_0027E978[data->grid], &data->grid_entry);
    data->grid = grid;
    func_09D190(&D_0027E978[grid], data, &low, &high, flags);
}

void func_18CA70(Object *object)
{
    Movement *movement = object->movement;
    State *data = object->data;

    if (object->state != 9 && object->state != 13 && object->state != 14 && object->state != 2) {
        if (func_03F438(&D_002843D0) && DistanceSquared(&D_002843D0.position, &object->position) < 64.0f)
            SetState(object, 9);
    }

    switch (object->state) {
    case 2:
        break;
    case 3:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            SetState(object, 4);
        break;
    case 4:
        if (func_084A40(object, 0))
            SetState(object, 5);
        break;
    case 5: {
        Vec4 *position;
        unsigned char i;

        func_031438(movement, object, &D_0026C588, movement->path, &data->path_point, 0x40);
        position = &object->position;
        for (i = 0; i < 12; i++) {
            if (i != data->slot) {
                Object *other = GetSlot(movement->group, i)->object;

                if (other != 0 && DistanceSquared(position, &other->position) <= 2.25f) {
                    func_20A188((0.25f * STEP), (0.25f * STEP), &data->launch, object, &other->position, &other->direction, other);
                    SetState(object, 13);
                }
            }
        }
        break;
    }
    case 6:
        object->timer -= 1.0f;
        if (object->timer <= 0.0f) {
            if (Random() <= 0.5f)
                SetState(object, 12);
            else
                SetState(object, 7);
        }
        break;
    case 7:
        if (func_084A40(object, 0))
            SetState(object, 6);
        break;
    case 8:
        if (func_084A40(object, 0))
            func_084C98(object, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        if (data->run_time != 0)
            data->run_time--;
        if (movement->group != 0 && GetSlot(movement->group, data->slot)->done == 1) {
            func_18D600(3.0f, 5.0f, 1.5707964f, object);
        } else {
            int moved = func_030678(D_002574C0, movement, object, &D_0026C558, 0);

            UpdateGrid(data);
            if (moved != 1 && data->run_time == 0)
                func_18D600(3.0f, 5.0f, 1.5707964f, object);
        }
        object->timer -= 1.0f;
        if (object->timer <= 0.0f)
            SetState(object, 10);
        break;
    case 10:
        if (func_084A40(object, 0)) {
            if (data->returns)
                SetState(object, 11);
            else
                SetState(object, 6);
        }
        break;
    case 11: {
        PathSettings *settings = &D_0026C528;

        if (!func_030678(D_002574C0, movement, object, settings, 0)) {
            if (Dot((Vec3 *)&object->direction, &data->direction) > 0.99f)
                SetState(object, 8);
            else
                func_0138E0(object, &movement->speed_x, &movement->speed_z, &data->direction, settings->turn);
        }
        break;
    }
    case 12:
        if (movement->group != 0 && GetSlot(movement->group, data->slot)->done == 1) {
            SetState(object, 6);
        } else {
            int moved = func_030678(D_002574C0, movement, object, &D_0026C4F8, 0);

            UpdateGrid(data);
            if (moved != 1)
                SetState(object, 6);
        }
        break;
    case 13:
        if (func_084A40(object, 0) && func_084DB0(object) == 2)
            func_084AC8(object, 0.0f, 3);
        if (func_20A378(&data->launch, object, 0.7f))
            SetState(object, 14);
        break;
    case 14:
        if (func_084A40(object, 0)) {
            func_0845F8(object, 1);
            func_0FB378(0x17, &object->position);
        }
        break;
    }
}
