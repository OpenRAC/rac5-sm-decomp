/* RAC5 role
 * Symbol: func_1EC9E8
 * Name: SurvivalBot::update
 * Kind: descriptive
 * Subsystem: Enemies / SurvivalBot behavior
 * Confidence: high
 * Behavior: Runs one frame of a SurvivalBot by the state byte at 0x45. The
 *   bot walks and turns, enters and leaves lift objects along eased paths,
 *   jumps down with a growing fall speed, opens a port object and appears at
 *   its exit, calls nearby bots, or is removed. In the states that allow it,
 *   the ground below is probed afterwards: the bot falls or is set on the
 *   floor, a fall of more than 8 units destroys it, landing on another bot
 *   destroys that bot, and two kinds of floor object change its direction or
 *   its stored height.
 * Evidence: The class callback table names this address SurvivalBot::update.
 *   func_1EE3B8 is the state request, func_1EE258 the walk step, func_1EE878
 *   the ground probe that returns the object below, func_1EED20 finds a nearby
 *   object by its class key, and func_1EC7C0 starts the removal of a bot. The
 *   key 0x4B929E8F of the port class and the names of the state fields are
 *   taken from the callback table and from these callees; the lift objects of
 *   key 0xF72A11E0 are not named.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1EDF08
 */

/* LEVEL_08.REL:0x1EDF08 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Object Object;

typedef struct Part {
    char pad00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad18[8];
    unsigned int key;
    char pad24[0x10];
} Part;

typedef struct Class {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct Node {
    struct Node *next;
    char pad04[0xB];
    unsigned char grid;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct Track Track;
typedef struct Emitter {
    char data[0x60];
} Emitter;

typedef struct State {
    Node node;
    char pad18[4];
    Object *target;
    void *spawner;
    char pad24[4];
    Vec3 from;
    float ground;
    Vec3 to;
    float fall_time;
    char pad48[0xC];
    float blend;
    Track *track;
    Emitter emitter;
    unsigned char field_BC;
    char padBD;
    unsigned char falling;
    unsigned char field_BF;
    unsigned char turn;
    unsigned char request;
    unsigned char released;
    unsigned char linked;
    int wait;
} State;

typedef struct Setup {
    union {
        Object *exit;
        unsigned char locked;
    };
} Setup;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char part;
    unsigned char state;
    unsigned char step;
    char pad47[0xD];
    Setup *setup;
    State *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct Grid {
    char data[0x68];
} Grid;

typedef struct Effect {
    char pad00[8];
    float duration;
} Effect;

typedef struct TrackSetup TrackSetup;
typedef struct EmitterSetup EmitterSetup;

extern "C" {
extern Effect D_002525C8;
extern EmitterSetup D_002525E8;
extern TrackSetup D_00252600;
extern Vec3 D_00261B08;
extern const float D_00276090;
extern Grid D_0027E978[];
extern Vec3 D_003EAA48;
extern Vec3 D_003EAA58;
extern struct {
    Sound *value;
} D_003EAA68;
extern Sound *D_003EAA6C;
extern Sound *D_003EAA70;
extern Sound *D_003EAA78;
extern Sound *D_003EAA7C;
extern Sound *D_003EAA84;

extern float sqrtf(float x);
extern Track *func_077DB8(void);
extern void func_077E48(Track *track, TrackSetup *setup, Vec3 *from, Vec3 *to, Vec3 *axis);
extern void func_078148(Track *track, TrackSetup *setup);
extern void func_07C820(Emitter *emitter, EmitterSetup *setup, Vec3 *position, Object *axes, Object *owner);
extern void func_07C9C8(Emitter *emitter);
extern void func_07CA28(Effect *effect, Object *object, int mode, Vec3 *direction, Vec3 *position);
extern void func_0845F8(Object *object, int notify);
extern float func_084A18(Object *object);
extern int func_084A40(Object *object, int channel);
extern void func_084C98(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern void func_088940(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern int func_089D30(Vec4 *low, Vec4 *high, Object *object);
extern void func_09D490(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_136FD0(Vec3 *out, const Object *axes, const Vec3 *in);
extern void func_1B9BA0(void *spawner, Object *object);
extern void func_1EC540(Object *object, unsigned char turn);
extern void func_1EC7C0(Object *object);
extern void func_1EC800(Object *object);
extern int func_1EC980(Object *object);
extern int func_1EE258(Object *object);
extern void func_1EE3B8(Object *object, unsigned char state);
extern void func_1EE5F0(Object *object);
extern void func_1EE618(Object *object, const Vec4 *forward);
extern Object *func_1EE878(Object *object, float *distance);
extern float func_1EEA08(Object *object, float reach);
extern int func_1EEC08(Object *object, float reach);
extern Object *func_1EED20(Object *object, unsigned int key, int nearest, float range);
extern void func_1EEEB0(Object *object, float range);
extern int func_1EF038(Object *object);
extern void func_1EF3C0(Object *object);
extern void func_1EF540(Object *object);
extern void func_1F0370(Object *object, int open);
extern Object *func_1F0B50(Object *object);
extern void func_1F1258(Object *object, int enabled);
extern void func_1F1988(Object *object, Object *user);
extern void func_1F1998(Object *object);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline const float *MinRef(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline float Min(const float &a, const float &b)
{
    return *MinRef(&a, &b);
}

static inline bool IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static inline bool IsZero(float a)
{
    return __builtin_fabsf(a) <= 0.00001f;
}

static inline bool IsSame(const Vec3 *a, const Vec4 *b)
{
    return IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Add(Vec4 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static inline void Add(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(Vec3 *out, const Vec4 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static inline void AddScaled(Vec3 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Lerp(Vec4 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static inline void Normalize(Vec3 *out, const Vec4 *in)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (square < 2.3841858e-07f) {
        Copy(out, in);
        return;
    }
    scale = 1.0f / Sqrt(square);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline float Cubic(float t, float a, float b, float c, float d)
{
    float square = t * t;

    return a * square * t + b * square + c * t + d;
}

static inline float Smooth(float a, float b, float t)
{
    if (t <= 0.0001f)
        return a;
    if (t >= 0.999f)
        return b;
    return (b - a) * (t * t * -2.0f * t + t * t * 3.0f) + a;
}

static inline unsigned int GetKey(const Object *object)
{
    return object->type->parts[object->part].key;
}

static inline bool IsInState(const Object *object, int state)
{
    return object->state == state;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags >> bit) & 1;
}

static inline unsigned int GetNodeFlags(const Object *object)
{
    const Part *part = &object->type->parts[object->part];
    unsigned int flags = (object->flags & 0x1420) | 1;

    if (part->field_0C)
        flags |= 0x80;
    if (part->field_10)
        flags |= 0x100;
    if (part->field_14)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, node->owner)) {
        int grid = SelectGrid(high.x - low.x, high.z - low.z);

        node->grid = grid;
        func_09D490(&D_0027E978[grid], node, &low, &high, flags);
    }
}

static inline void Unlink(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static inline void LinkNode(Object *object, State *data)
{
    InsertNode(&data->node, GetNodeFlags(object));
    data->linked = 1;
}

static inline void UnlinkNode(State *data)
{
    Unlink(&data->node);
    data->linked = 0;
}

static inline void StartFall(Object *object, State *data)
{
    if (data->fall_time == 0.0f) {
        data->falling = 1;
        func_084C98(object, 9, 0.1f, 0, 1, 0.0f);
        data->ground = object->position.y;
    }
    data->fall_time += 1.0f;
}

static inline void CheckFall(Object *object, State *data)
{
    if (data->ground - object->position.y > 8.0f) {
        PlaySound(object, D_003EAA70);
        func_1EC7C0(object);
    }
}

extern "C" void func_1EC9E8(Object *object)
{
    State *data = object->data;
    Vec3 vector;

    data->field_BC = 0;
    if (func_1EC980(object)) {
        func_1EE3B8(object, data->request);
        data->request = 0;
    }
    if (data->wait)
        data->wait--;
    switch (object->state) {
    case 26:
        if (object->step == 0) {
            PlaySound(object, D_003EAA78);
            AddScaled(&vector, &object->position, &object->up, 3.0f);
            func_07C820(&data->emitter, &D_002525E8, &vector, object, object);
            object->step = 1;
        } else if (object->step == 1) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 0.0f) {
                AddScaled(&vector, &object->position, &object->up, 3.0f);
                func_07CA28(&D_002525C8, object, 1, &D_00261B08, &vector);
                object->timer = 0.0f;
                object->step = 2;
            }
        } else if (object->step == 2) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= D_002525C8.duration) {
                object->timer = 0.0f;
                object->step = 3;
                func_07C9C8(&data->emitter);
            }
        } else {
            object->timer += 1.0f;
            if (object->timer > 10.0f) {
                object->step = 0;
                object->timer = 0.0f;
                LinkNode(object, data);
                func_1EEEB0(object, 0.5f);
                object->flags &= ~0x20;
                func_1EE3B8(object, 3);
                data->target = 0;
            }
        }
        break;
    case 3:
        func_1EE258(object);
        break;
    case 2:
        if (func_084A40(object, 0))
            func_084C98(object, 3, 0.1f, 0, 1, 0.0f);
        if (func_1EEA08(object, 0.5f) == 0.0f)
            func_1EC540(object, data->turn);
        break;
    case 5:
        object->timer += 1.0f;
        if (object->timer > 37.0f) {
            Object *gate;

            func_1EC800(object);
            gate = func_1EED20(object, 0x3D81ECB2, 1, 0.5f);
            if (gate && !(gate->flags & 6) && !gate->setup->locked)
                func_1F1258(gate, 0);
            func_1EEEB0(object, 0.5f);
        }
        break;
    case 8:
        if (func_1EE258(object) && data->wait == 0) {
            data->target = func_1EED20(object, 0xF72A11E0, 0, 0.5f);
            if (data->target) {
                func_1EE3B8(object, 9);
                func_084C98(object, 3, 0.1f, 0, 1, 0.0f);
            }
        }
        break;
    case 9: {
        float time = func_084A18(data->target);
        bool same;

        Normalize(&vector, &data->target->forward);
        same = IsSame(&vector, &object->forward);
        if (same ? time >= 0.33333334f && time <= 0.4f : time >= 0.96666664f && time <= 1.0333333f) {
            Vec3 offset;

            object->timer = 0.0f;
            func_1EED20(object, 0x3D81ECB2, 1, 1.0f);
            Copy(&data->from, &object->position);
            if (same)
                func_136FD0(&offset, data->target, &D_003EAA48);
            else
                func_136FD0(&offset, data->target, &D_003EAA58);
            Add(&data->to, &data->target->position, &offset);
            func_1EE3B8(object, 10);
        }
        break;
    }
    case 10:
        object->timer += 1.0f;
        Lerp(&object->position, &data->from, &data->to, Cubic(data->blend, 0.0f, -1.0f, 2.0f, 0.0f));
        data->blend += (0.10000001f * STEP);
        func_1EF3C0(object);
        if (data->blend >= 1.0f) {
            data->blend = 0.0f;
            func_1EE3B8(object, 11);
            PlaySound(object, D_003EAA6C);
            func_1F1988(data->target, object);
        }
        break;
    case 12: {
        bool same;
        float time;

        Normalize(&vector, &data->target->forward);
        same = IsSame(&vector, &object->forward);
        time = func_084A18(data->target);
        if (same ? time >= 1.1666666f : time >= 0.56666666f && time <= 0.6333333f) {
            object->timer = 0.0f;
            func_1EE3B8(object, 13);
            func_084C98(object, 9, 0.1f, 0, 1, 0.0f);
            func_1F1998(data->target);
            data->target = 0;
        }
        break;
    }
    case 13:
        object->timer += 1.0f;
        object->position.y -= object->timer * 0.015679998f;
        Scale(&vector, &object->forward, 0.072f);
        Add(&object->position, &vector);
        func_1EF3C0(object);
        if (object->position.y <= data->ground) {
            object->timer = 0.0f;
            func_1EE5F0(object);
            func_1EE3B8(object, 27);
            data->wait = 20;
        }
        break;
    case 28:
        if (func_084A40(object, 0))
            func_1EC540(object, data->turn);
        break;
    case 15:
    case 16:
        if (func_1EE258(object) && object->state == 16) {
            func_1EE3B8(object, 15);
            func_084C98(object, 5, 0.1f, 0, 1, 0.0f);
        }
        /* fall through */
    case 17: {
        Object *port = func_1EED20(object, 0x5B0E7156, 0, 0.03f);

        if (port && port->setup->exit && DistanceSquared(&port->position, &object->position) < 0.2f) {
            if (port->state == 0) {
                data->target = port;
                func_1EE3B8(object, 18);
                func_1F0370(data->target, 1);
            } else {
                func_1EE3B8(object, 17);
            }
        }
        if (object->state == 2)
            func_1EE3B8(object, 16);
        break;
    }
    case 18: {
        float time = func_084A18(object);

        func_1EEA08(object, 0.5f);
        if (time > 0.4f && time < 0.8f && data->track == 0) {
            Copy(&data->to, &data->target->position);
            data->to.y += D_00276090;
            data->track = func_077DB8();
            func_077E48(data->track, &D_00252600, &data->from, &data->to, &D_00261B08);
        } else if (time > 0.8f) {
            if (data->track) {
                func_1EF540(object);
                data->track = 0;
            }
        } else if (data->track) {
            func_078148(data->track, &D_00252600);
        }
        if (func_084A40(object, 0) && IsInState(data->target, 3))
            func_1EE3B8(object, 25);
        data->field_BF = 0;
        break;
    }
    case 25:
        if (object->step == 0) {
            AddScaled(&vector, &object->position, &object->up, 3.0f);
            func_07CA28(&D_002525C8, object, 0, &D_00261B08, &vector);
            object->flags |= 0x20;
            UnlinkNode(data);
            PlaySound(object, D_003EAA7C);
            object->step = 1;
        } else if (object->step == 1) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 0.6f) {
                object->timer = 0.0f;
                object->step = 2;
            }
        } else {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= D_002525C8.duration) {
                func_1EE3B8(object, 26);
                object->timer = 0.0f;
                object->step = 0;
                func_1F0370(data->target, 0);
                Copy(&object->position, &data->target->setup->exit->position);
                func_1EF3C0(object);
                func_1EE5F0(object);
            }
        }
        break;
    case 21:
        if (func_1EE258(object) && func_1EEC08(object, 0.0f)) {
            object->timer = 0.0f;
            Copy(&data->from, &object->position);
            AddScaled(&data->to, &data->from, &object->forward, 0.213f);
            data->to.y -= 0.6f;
            func_1EE3B8(object, 22);
            func_084C98(object, 10, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 22: {
        float middle;

        object->position.x = Lerp(data->from.x, data->to.x, data->blend);
        object->position.z = Lerp(data->from.z, data->to.z, data->blend);
        middle = (data->from.y + data->to.y) * 0.5f + 0.5f;
        if (data->blend <= 0.5f)
            object->position.y = Smooth(data->from.y, middle, data->blend * 2.0f);
        else
            object->position.y = Smooth(middle, data->to.y, (data->blend - 0.5f) * 2.0f);
        data->blend += (0.050000004f * STEP);
        func_1EF3C0(object);
        if (data->blend >= 1.0f) {
            object->position.y = data->ground - 0.6f;
            object->timer = 0.0f;
            data->blend = 0.0f;
            func_084C98(object, 15, 0.1f, 0, 1, data->blend);
            func_1EE3B8(object, 23);
        }
        break;
    }
    case 23:
        data->target = func_1F0B50(object);
        PlaySound(object, D_003EAA68.value);
        func_1B9BA0(data->spawner, object);
        UnlinkNode(data);
        object->flags |= 0x10;
        data->released = 1;
        break;
    case 30:
        PlaySound(object, D_003EAA84);
        /* fall through */
    case 32:
        func_0845F8(object, 1);
        return;
    default:
        func_1EE3B8(object, 2);
        break;
    }
    if (func_1EF038(object)) {
        float distance = 0.0f;
        Object *floor = func_1EE878(object, &distance);

        distance -= 0.2f;
        if (floor == 0) {
            StartFall(object, data);
            object->position.y -= data->fall_time * 0.015679998f;
            func_1EF3C0(object);
            CheckFall(object, data);
        } else if (distance >= 0.2f) {
            StartFall(object, data);
            object->position.y -= Min(distance, data->fall_time * 0.015679998f);
            func_1EF3C0(object);
            CheckFall(object, data);
        } else if (data->falling) {
            float height = data->ground - object->position.y;

            data->ground = 0.0f;
            data->fall_time = 0.0f;
            if (height > 1.55f) {
                object->position.y -= distance;
                func_1EF3C0(object);
                func_1EE3B8(object, 32);
                return;
            }
            if (GetKey(floor) == GetKey(object)) {
                PlaySound(object, D_003EAA70);
                func_1EC7C0(floor);
            } else if (GetKey(floor) == 0xBF4AB208) {
                func_1EE618(object, &floor->forward);
                data->ground = object->position.y;
            } else if (GetKey(floor) == 0xF3066045) {
                data->ground = object->position.y - 0.05f;
            }
            func_1EE3B8(object, 27);
            data->falling = 0;
        } else if (!IsZero(distance) && distance < 0.2f) {
            object->position.y -= distance;
            func_1EF3C0(object);
            if (GetKey(floor) != 0xF3066045)
                data->ground = object->position.y;
        } else if (floor && GetKey(floor) == 0xBF4AB208) {
            if (DistanceSquared(&object->position, &floor->position) < 0.25f)
                func_1EE618(object, &floor->forward);
            if (GetKey(floor) != 0xF3066045)
                data->ground = object->position.y;
        }
    }
}
