/* RAC5 role
 * Symbol: func_1E26D0
 * Name: SetPathActorState
 * Kind: descriptive
 * Subsystem: Moby classes / Path actors
 * Confidence: high
 * Behavior: Moves a path actor from its state to another one. Leaving the
 *   states 6, 11 and 16 clears a bit of its path node unless the next state is
 *   7, and leaving state 13 clears two object flags. The new state then sets
 *   its animation and data: it places the actor on its path, attaches it to a
 *   carrier, whose rider it hurts, or drops it from there, saves its facing
 *   for later, removes its collision proxy, clears its movement, or files it
 *   in its group again near a point ahead of it. States 0, 1 and 4 continue as
 *   states 10, 11 and 13.
 * Evidence: The accepted callers pass the object and a state, and the
 *   function stores it at 0x45. func_07D258 and func_07D358 start animations,
 *   func_0315A8 places a frame at the start of a path, func_095BC8 removes a
 *   proxy from a pool, func_02BA58 enables or disables an object, and
 *   func_16A450 files an object in a group slot. The class of the actor and
 *   the names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E26D0; one complete USA placement
 */

/* LEVEL_10.REL:0x1E26D0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    char pad_00[0x18];
    unsigned char unk_18_0 : 2;
    unsigned char walking : 1;
    unsigned char unk_18_3 : 5;
    char pad_19[3];
} Node;

typedef struct {
    char pad_00[0x58];
    Node *nodes;
} Group;

typedef struct {
    float target_x;
    float target_z;
    float direction_x;
    float direction_z;
    char pad_10[0xC];
    Vec3 velocity;
    char pad_28[8];
    Group *group;
    char pad_34[4];
    void *path;
    Object *carrier;
} Settings;

typedef struct {
    unsigned short id;
    char pad_02;
    unsigned char set;
} Proxy;

typedef struct {
    char pad_00[4];
    Proxy proxy;
    char pad_08[0x20];
    Vec3 facing;
    char pad_34[0x28];
    unsigned char carried;
    char pad_5D[3];
    Object *partner;
    char pad_64[5];
    unsigned char node;
    unsigned char waypoint;
    unsigned char animation;
} State;

typedef struct {
    char pad_00[0x20];
    int (*damage)(Object *object, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Object *source, float amount);
} Class;

typedef struct {
    char pad_00[8];
    float speed;
} Motion;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class_40;
    char pad_44;
    unsigned char state;
    unsigned char next_state;
    char pad_47;
    Motion *motion;
    char pad_4C[8];
    Settings *settings;
    State *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    unsigned char animation;
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char blend;
} Death;

extern "C" {
extern const Vec3 D_002342E8;
extern const Death D_00234308;
extern Pool D_00238AF8[];

extern float sqrtf(float x);
extern void func_02BA58(Object *object, int enable);
extern int func_030D70(Settings *settings, Vec3 *position, int flag);
extern void func_0315A8(Settings *settings, Object *object, void *path, unsigned char *waypoint);
extern void func_0745B8(Object *object);
extern void func_07D188(Object *object, float time, unsigned int animation);
extern float func_07D258(Object *object, unsigned int animation);
extern void func_07D358(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern Object *func_084C50(Object *object);
extern void func_095BC8(Pool *pool, unsigned int id);
extern void func_123D68(Vec4 *out, const Object *matrix, const Vec3 *in);
extern void func_1253F0(Vec4 *right, Vec4 *up, const Vec3 *forward);
extern int func_16A450(Group *group, Object *object, Settings *settings, float a, float b);
void func_1E26D0(Object *object, int state);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(Object *to, const Object *from)
{
    to->forward.x = from->forward.x;
    to->forward.y = from->forward.y;
    to->forward.z = from->forward.z;
    to->forward.w = from->forward.w;
    to->right.x = from->right.x;
    to->right.y = from->right.y;
    to->right.z = from->right.z;
    to->right.w = from->right.w;
    to->up.x = from->up.x;
    to->up.y = from->up.y;
    to->up.z = from->up.z;
    to->up.w = from->up.w;
    to->position.x = from->position.x;
    to->position.y = from->position.y;
    to->position.z = from->position.z;
    to->position.w = from->position.w;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *by, float scale)
{
    v->x += by->x * scale;
    v->y += by->y * scale;
    v->z += by->z * scale;
}

static __inline__ void NormalizeFlat(Vec3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 2.384185791015625e-7f)
        return;
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
}


static __inline__ void SetTarget(Settings *settings, float x, float z)
{
    settings->target_x = x;
    settings->target_z = z;
}

static __inline__ void FaceAwayFromCarrier(Object *object, Settings *settings, Vec4 *position)
{
    Vec3 direction;

    settings->target_x = position->x;
    settings->target_z = position->z;
    func_123D68(position, settings->carrier, &D_002342E8);
    direction.y = 0.0f;
    direction.x = settings->target_x - position->x;
    direction.z = settings->target_z - position->z;
    NormalizeFlat(&direction);
    func_1253F0(&object->right, &object->up, &direction);
    Copy((Vec3 *)&object->forward, &direction);
}

static __inline__ Node *GetNode(Settings *settings, int index)
{
    return &settings->group->nodes[index];
}

static __inline__ void Release(Pool *pool, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_095BC8(pool, *id);
        *id = 0xFFFF;
    }
}

void func_1E26D0(Object *object, int state)
{
    Settings *settings = object->settings;
    State *data = object->data;

    switch (object->state) {
    case 6:
    case 11:
    case 16:
        if (state != 7)
            GetNode(settings, data->node)->walking = 0;
        break;
    case 13:
        object->flags &= ~0x40000;
        object->flags &= ~0x400;
        data->carried = 0;
        break;
    }
    switch (state) {
    case 0:
        data->animation = 4;
        func_07D258(object, 4);
        state = 10;
        break;
    case 1:
        state = 11;
        GetNode(settings, data->node)->walking = 1;
        func_0315A8(settings, object, settings->path, &data->waypoint);
        data->animation = 5;
        func_07D258(object, 5);
        break;
    case 4: {
        Object *carrier;
        Object *rider;

        data->animation = 7;
        func_07D188(object, 0.0f, 7);
        carrier = settings->carrier;
        rider = func_084C50(carrier);
        if (rider) {
            func_02BA58(carrier, 0);
            rider->class_40->damage(rider, 0, 1, 0, 0, object, 1.0f);
        }
        CopyMatrix(object, carrier);
        state = 13;
        data->carried = 1;
        object->flags |= 0x40000;
        object->flags |= 0x400;
        break;
    }
    case 2:
        object->flags |= 0x400;
        data->animation = 4;
        func_07D258(object, 4);
        FaceAwayFromCarrier(object, settings, &object->position);
        data->partner->state = 1;
        object->next_state = 0;
        break;
    case 6:
        GetNode(settings, data->node)->walking = 1;
        data->animation = 4;
        func_07D258(object, 4);
        break;
    case 10:
        settings->velocity.x = 0.0f;
        settings->velocity.z = 0.0f;
        settings->velocity.y = 0.0f;
        settings->direction_x = 0.0f;
        settings->direction_z = 0.0f;
        data->animation = 4;
        func_07D358(object, 4, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
        if (object->state >= 11 && object->state <= 13) {
            Copy(&data->facing, (Vec3 *)&object->forward);
            object->next_state = object->state;
        } else if (object->state == 2) {
            Copy(&data->facing, (Vec3 *)&object->forward);
            object->next_state = 12;
        } else {
            object->next_state = 0xFF;
        }
        data->animation = 3;
        func_07D358(object, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        Release(&D_00238AF8[data->proxy.set], &data->proxy.id);
        Death death;
        death = D_00234308;
        object->flags |= 8;
        object->next_state = 0;
        func_07D358(object, death.animation, death.blend * 0.01f, 0, 1, 0.0f);
        break;
    case 9:
        func_0745B8(object);
        break;
    case 11:
        GetNode(settings, data->node)->walking = 1;
        data->animation = 5;
        func_07D358(object, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 12:
        object->flags &= ~0x400;
        data->animation = 5;
        func_07D358(object, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 15:
        func_07D358(object, 2, 0.15f, 0, 1, 0.3333333432674408f);
        object->motion->speed = 2.0f;
        break;
    case 16: {
        Vec3 point;

        GetNode(settings, data->node)->walking = 1;
        data->animation = 6;
        func_07D358(object, 6, 0.15f, 0, 1, 0.0f);
        Copy(&point, (Vec3 *)&object->position);
        AddScaled(&point, (Vec3 *)&object->forward, 10.0f);
        func_030D70(settings, &point, 0);
        SetTarget(settings, point.x, point.z);
        object->timer = 45.0f;
        data->node = func_16A450(settings->group, object, settings, 0.6f, 0.6f);
        break;
    }
    }
    object->state = state;
}
