/* RAC5 role
 * Symbol: func_15C260
 * Name: ChangeCrabState
 * Kind: descriptive
 * Subsystem: Moby classes / Crab
 * Confidence: medium
 * Behavior: Changes the state of a crab. It does nothing when both states
 *   are equal. Leaving a state gives back the anchor slot, clears a flag of
 *   the group member or reports the member as not ready. Except for changes
 *   between states 11 and 12 the speeds are cleared. Entering a state starts
 *   its animation with a blend of 0.15 and sets its timer, target point or
 *   start speed. The old state is kept in the record and the new one is stored
 *   in the object.
 * Evidence: The two switches read the old and the new state, and the callers
 *   pass the state byte at 0x45 as the old one. func_16CA18 and func_16CC50
 *   mark a member ready or not ready, func_15D498 takes an anchor slot,
 *   func_095858 removes the entry from the collision grid and func_084EF0
 *   picks a random point in a volume. func_15BF00 to func_15BF88 are entry
 *   steps of single states. The activation callback of the Crab class at
 *   0x1597A0 calls this function with its start state; the original state
 *   names are unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15C260; one complete USA placement
 */

/* LEVEL_01.REL:0x15C260 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Member {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Member;

typedef struct Group {
    char pad00[0x58];
    Member *members;
} Group;

typedef struct AnchorData {
    char pad00[0x140];
    unsigned char flags[8];
} AnchorData;

typedef struct Anchor {
    char pad00[0x54];
    AnchorData *data;
} Anchor;

typedef struct Settings {
    float target_x;
    float target_z;
    float turn_x;
    float turn_z;
    void *area;
    char pad14[8];
    float speed;
    float side_speed;
    float up_speed;
    char pad28;
    unsigned char ground;
    char pad2A[2];
    void *volume;
    char pad30[4];
    Anchor *anchor;
    Group *group;
    void *path;
} Settings;

typedef struct Record68 {
    char pad00[0x68];
} Record68;

typedef struct State {
    char pad00[0x20];
    unsigned short handle;
    char pad22;
    unsigned char grid;
    char pad24[0x3C];
    int timer;
    int delay;
    char pad68[0x14];
    signed char slot;
    unsigned char waiting;
    unsigned char arrived;
    unsigned char previous;
    unsigned char member;
    unsigned char placed;
} State;

typedef struct Pose {
    char pad00[8];
    float rate;
} Pose;

typedef struct Object {
    char pad00[0x45];
    unsigned char state;
    char pad46[2];
    Pose *pose;
    char pad4C[8];
    Settings *settings;
    State *data;
    char pad5C[8];
    unsigned int flags;
} Object;

typedef struct Motion {
    char pad00[0x18];
    float speed;
    float gravity;
    float height;
} Motion;

extern Motion D_0021E998;
extern Record68 D_0022F6F8[];

extern int rand(void);
extern float sqrtf(float value);
extern float func_026EC8(void);
extern void func_031320(Settings *settings, Object *object, void *path, unsigned char *placed);
extern void func_07CB58(Object *object, float blend, unsigned int animation);
extern void func_07CD28(Object *object, unsigned int animation, float blend, int start, int loop, float offset);
extern int func_07CE40(Object *object);
extern void func_084EC8(void *volume, Vec4 *position);
extern void func_084EF0(void *volume, Vec4 *position);
extern void func_095858(Record68 *grid, unsigned int handle);
extern void func_15A4F0(Object *object);
extern void func_15B340(Object *object);
extern void func_15BF00(Object *object);
extern void func_15BF88(Object *object);
extern int func_15D3A0(void);
extern void func_15D498(Anchor *anchor, Object *object, int slot);
extern void func_16CA18(Group *group, int member);
extern void func_16CC50(Group *group, int member);

static __inline__ void Play(Object *object, int animation)
{
    func_07CD28(object, animation, 0.15f, 0, 1, 0.0f);
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ Member *GetMember(Group *group, int index)
{
    return &group->members[index];
}

static __inline__ void Release(Record68 *grid, State *data)
{
    if (data->handle != 0xFFFF) {
        func_095858(grid, data->handle);
        data->handle = 0xFFFF;
    }
}

void func_15C260(Object *object, unsigned char from, unsigned char to)
{
    Settings *settings = object->settings;
    State *data = object->data;
    Vec4 position;
    float time;

    if (from == to)
        return;
    switch (from) {
    case 18:
        if (to != 19) {
            settings->anchor->data->flags[data->slot] &= ~1;
            data->slot = -1;
        }
        break;
    case 8:
        if (to != 24 && settings->group)
            GetMember(settings->group, data->member)->flags &= ~4;
        break;
    case 13:
        data->delay = (int)(func_026EC8() * 15.0f);
    case 11:
    case 12:
    case 14:
        if (to != 13 && to != 14 && to != 11 && to != 12 && settings->group)
            func_16CC50(settings->group, data->member);
        break;
    }
    if ((from != 11 && to != 12) || (to != 11 && from != 12)) {
        settings->speed = 0.0f;
        settings->up_speed = 0.0f;
        settings->side_speed = 0.0f;
        settings->turn_x = 0.0f;
        settings->turn_z = 0.0f;
    }
    switch (to) {
    case 1:
        func_15A4F0(object);
        break;
    case 0:
        func_07CB58(object, 0.0f, 6);
        to = 4;
        data->timer = func_15D3A0();
        data->waiting = 1;
        break;
    case 4:
        Play(object, 6);
        data->timer = func_15D3A0();
        data->waiting = 1;
        break;
    case 5:
    case 9:
        Play(object, 15);
        data->waiting = 0;
        break;
    case 6:
    case 7:
    case 10:
        Play(object, 11);
        object->pose->rate = RandRange(0.6f, 1.4f);
        break;
    case 2:
        func_031320(settings, object, settings->path, &data->placed);
        time = sqrtf(D_0021E998.height * 2.0f / D_0021E998.gravity);
        settings->speed = D_0021E998.speed;
        settings->up_speed = time * D_0021E998.gravity;
        settings->ground = 2;
        func_07CB58(object, 0.0f, 10);
        break;
    case 8:
        if (settings->group)
            GetMember(settings->group, data->member)->flags |= 4;
        Play(object, 15);
        break;
    case 22:
        Play(object, 6);
        data->timer = RandInt(120, 180);
        break;
    case 11:
        if (settings->group)
            func_16CA18(settings->group, data->member);
        if (func_07CE40(object) != 15)
            Play(object, 15);
        break;
    case 13:
        data->timer = 0;
        Play(object, 0);
        break;
    case 15:
        Play(object, 18);
        func_084EC8(settings->volume, &position);
        settings->target_x = position.x;
        settings->target_z = position.z;
        break;
    case 25:
        if (from == 20)
            func_15D498(settings->anchor, object, data->slot);
        else if (from == 19 && data->slot != -1)
            settings->anchor->data->flags[data->slot] &= ~1;
        object->flags |= 8;
        Release(&D_0022F6F8[data->grid], data);
        Play(object, 3);
        break;
    case 26:
        Play(object, 4);
        break;
    case 14:
        Play(object, 1);
        break;
    case 16:
        func_15B340(object);
        break;
    case 17:
        if (settings->volume)
            func_084EF0(settings->volume, &position);
        else
            func_084EF0(settings->area, &position);
        settings->target_x = position.x;
        settings->target_z = position.z;
        data->timer = RandInt(90, 150);
        data->arrived = 1;
        data->waiting = 1;
        break;
    case 18:
        Play(object, 18);
        break;
    case 19:
        Play(object, 13);
        break;
    case 20:
        func_15BF00(object);
        break;
    case 21:
        func_15BF88(object);
        break;
    case 23:
        data->timer = rand() % 30 + 90;
        Play(object, 18);
        break;
    case 24:
        Play(object, 5);
        break;
    }
    data->previous = from;
    object->state = to;
}
