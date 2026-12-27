/* RAC5 role
 * Symbol: func_192490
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
 *   func_193E60 is the state request, func_193D00 the walk step, func_194320
 *   the ground probe that returns the object below, func_1947C8 finds a nearby
 *   object by its class key, and func_192268 starts the removal of a bot. The
 *   key 0x4B929E8F of the port class and the names of the state fields are
 *   taken from the callback table and from these callees; the lift objects of
 *   key 0xF72A11E0 are not named.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1938A8
 */

/* LEVEL_24.REL:0x1938A8 */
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
extern Effect D_001D9CC0;
extern EmitterSetup D_001D9CE0;
extern TrackSetup D_001D9CF8;
extern Vec3 D_001E8C08;
extern const float D_001F4D30;
extern Grid D_001FB5F8[];
extern Vec3 D_00362228;
extern Vec3 D_00362238;
extern struct {
    Sound *value;
} D_00362248;
extern Sound *D_0036224C;
extern Sound *D_00362250;
extern Sound *D_00362258;
extern Sound *D_0036225C;
extern Sound *D_00362264;

extern float sqrtf(float x);
extern Track *func_06BBB0(void);
extern void func_06BC40(Track *track, TrackSetup *setup, Vec3 *from, Vec3 *to, Vec3 *axis);
extern void func_06BF40(Track *track, TrackSetup *setup);
extern void func_06F700(Emitter *emitter, EmitterSetup *setup, Vec3 *position, Object *axes, Object *owner);
extern void func_06F8A8(Emitter *emitter);
extern void func_06F908(Effect *effect, Object *object, int mode, Vec3 *direction, Vec3 *position);
extern void func_076D68(Object *object, int notify);
extern float func_077188(Object *object);
extern int func_0771B0(Object *object, int channel);
extern void func_077408(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern void func_07B0B0(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern int func_07C030(Vec4 *low, Vec4 *high, Object *object);
extern void func_08E370(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_11B8D8(Vec3 *out, const Object *axes, const Vec3 *in);
extern void func_16F290(void *spawner, Object *object);
extern void func_191FE8(Object *object, unsigned char turn);
extern void func_192268(Object *object);
extern void func_1922A8(Object *object);
extern int func_192428(Object *object);
extern int func_193D00(Object *object);
extern void func_193E60(Object *object, unsigned char state);
extern void func_194098(Object *object);
extern void func_1940C0(Object *object, const Vec4 *forward);
extern Object *func_194320(Object *object, float *distance);
extern float func_1944B0(Object *object, float reach);
extern int func_1946B0(Object *object, float reach);
extern Object *func_1947C8(Object *object, unsigned int key, int nearest, float range);
extern void func_194958(Object *object, float range);
extern int func_194AE0(Object *object);
extern void func_194E68(Object *object);
extern void func_194FE8(Object *object);
extern void func_195E18(Object *object, int open);
extern Object *func_1965F8(Object *object);
extern void func_196D00(Object *object, int enabled);
extern void func_197430(Object *object, Object *user);
extern void func_197440(Object *object);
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
        func_07B0B0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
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

    if (func_07C030(&low, &high, node->owner)) {
        int grid = SelectGrid(high.x - low.x, high.z - low.z);

        node->grid = grid;
        func_08E370(&D_001FB5F8[grid], node, &low, &high, flags);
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
        func_077408(object, 9, 0.1f, 0, 1, 0.0f);
        data->ground = object->position.y;
    }
    data->fall_time += 1.0f;
}

static inline void CheckFall(Object *object, State *data)
{
    if (data->ground - object->position.y > 8.0f) {
        PlaySound(object, D_00362250);
        func_192268(object);
    }
}

extern "C" void func_192490(Object *object)
{
    State *data = object->data;
    Vec3 vector;

    data->field_BC = 0;
    if (func_192428(object)) {
        func_193E60(object, data->request);
        data->request = 0;
    }
    if (data->wait)
        data->wait--;
    switch (object->state) {
    case 26:
        if (object->step == 0) {
            PlaySound(object, D_00362258);
            AddScaled(&vector, &object->position, &object->up, 3.0f);
            func_06F700(&data->emitter, &D_001D9CE0, &vector, object, object);
            object->step = 1;
        } else if (object->step == 1) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 0.0f) {
                AddScaled(&vector, &object->position, &object->up, 3.0f);
                func_06F908(&D_001D9CC0, object, 1, &D_001E8C08, &vector);
                object->timer = 0.0f;
                object->step = 2;
            }
        } else if (object->step == 2) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= D_001D9CC0.duration) {
                object->timer = 0.0f;
                object->step = 3;
                func_06F8A8(&data->emitter);
            }
        } else {
            object->timer += 1.0f;
            if (object->timer > 10.0f) {
                object->step = 0;
                object->timer = 0.0f;
                LinkNode(object, data);
                func_194958(object, 0.5f);
                object->flags &= ~0x20;
                func_193E60(object, 3);
                data->target = 0;
            }
        }
        break;
    case 3:
        func_193D00(object);
        break;
    case 2:
        if (func_0771B0(object, 0))
            func_077408(object, 3, 0.1f, 0, 1, 0.0f);
        if (func_1944B0(object, 0.5f) == 0.0f)
            func_191FE8(object, data->turn);
        break;
    case 5:
        object->timer += 1.0f;
        if (object->timer > 37.0f) {
            Object *gate;

            func_1922A8(object);
            gate = func_1947C8(object, 0x3D81ECB2, 1, 0.5f);
            if (gate && !(gate->flags & 6) && !gate->setup->locked)
                func_196D00(gate, 0);
            func_194958(object, 0.5f);
        }
        break;
    case 8:
        if (func_193D00(object) && data->wait == 0) {
            data->target = func_1947C8(object, 0xF72A11E0, 0, 0.5f);
            if (data->target) {
                func_193E60(object, 9);
                func_077408(object, 3, 0.1f, 0, 1, 0.0f);
            }
        }
        break;
    case 9: {
        float time = func_077188(data->target);
        bool same;

        Normalize(&vector, &data->target->forward);
        same = IsSame(&vector, &object->forward);
        if (same ? time >= 0.33333334f && time <= 0.4f : time >= 0.96666664f && time <= 1.0333333f) {
            Vec3 offset;

            object->timer = 0.0f;
            func_1947C8(object, 0x3D81ECB2, 1, 1.0f);
            Copy(&data->from, &object->position);
            if (same)
                func_11B8D8(&offset, data->target, &D_00362228);
            else
                func_11B8D8(&offset, data->target, &D_00362238);
            Add(&data->to, &data->target->position, &offset);
            func_193E60(object, 10);
        }
        break;
    }
    case 10:
        object->timer += 1.0f;
        Lerp(&object->position, &data->from, &data->to, Cubic(data->blend, 0.0f, -1.0f, 2.0f, 0.0f));
        data->blend += (0.10000001f * STEP);
        func_194E68(object);
        if (data->blend >= 1.0f) {
            data->blend = 0.0f;
            func_193E60(object, 11);
            PlaySound(object, D_0036224C);
            func_197430(data->target, object);
        }
        break;
    case 12: {
        bool same;
        float time;

        Normalize(&vector, &data->target->forward);
        same = IsSame(&vector, &object->forward);
        time = func_077188(data->target);
        if (same ? time >= 1.1666666f : time >= 0.56666666f && time <= 0.6333333f) {
            object->timer = 0.0f;
            func_193E60(object, 13);
            func_077408(object, 9, 0.1f, 0, 1, 0.0f);
            func_197440(data->target);
            data->target = 0;
        }
        break;
    }
    case 13:
        object->timer += 1.0f;
        object->position.y -= object->timer * 0.015679998f;
        Scale(&vector, &object->forward, 0.072f);
        Add(&object->position, &vector);
        func_194E68(object);
        if (object->position.y <= data->ground) {
            object->timer = 0.0f;
            func_194098(object);
            func_193E60(object, 27);
            data->wait = 20;
        }
        break;
    case 28:
        if (func_0771B0(object, 0))
            func_191FE8(object, data->turn);
        break;
    case 15:
    case 16:
        if (func_193D00(object) && object->state == 16) {
            func_193E60(object, 15);
            func_077408(object, 5, 0.1f, 0, 1, 0.0f);
        }
        /* fall through */
    case 17: {
        Object *port = func_1947C8(object, 0x5B0E7156, 0, 0.03f);

        if (port && port->setup->exit && DistanceSquared(&port->position, &object->position) < 0.2f) {
            if (port->state == 0) {
                data->target = port;
                func_193E60(object, 18);
                func_195E18(data->target, 1);
            } else {
                func_193E60(object, 17);
            }
        }
        if (object->state == 2)
            func_193E60(object, 16);
        break;
    }
    case 18: {
        float time = func_077188(object);

        func_1944B0(object, 0.5f);
        if (time > 0.4f && time < 0.8f && data->track == 0) {
            Copy(&data->to, &data->target->position);
            data->to.y += D_001F4D30;
            data->track = func_06BBB0();
            func_06BC40(data->track, &D_001D9CF8, &data->from, &data->to, &D_001E8C08);
        } else if (time > 0.8f) {
            if (data->track) {
                func_194FE8(object);
                data->track = 0;
            }
        } else if (data->track) {
            func_06BF40(data->track, &D_001D9CF8);
        }
        if (func_0771B0(object, 0) && IsInState(data->target, 3))
            func_193E60(object, 25);
        data->field_BF = 0;
        break;
    }
    case 25:
        if (object->step == 0) {
            AddScaled(&vector, &object->position, &object->up, 3.0f);
            func_06F908(&D_001D9CC0, object, 0, &D_001E8C08, &vector);
            object->flags |= 0x20;
            UnlinkNode(data);
            PlaySound(object, D_0036225C);
            object->step = 1;
        } else if (object->step == 1) {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 0.6f) {
                object->timer = 0.0f;
                object->step = 2;
            }
        } else {
            object->timer += (1.0f / 25.0f);
            if (object->timer >= D_001D9CC0.duration) {
                func_193E60(object, 26);
                object->timer = 0.0f;
                object->step = 0;
                func_195E18(data->target, 0);
                Copy(&object->position, &data->target->setup->exit->position);
                func_194E68(object);
                func_194098(object);
            }
        }
        break;
    case 21:
        if (func_193D00(object) && func_1946B0(object, 0.0f)) {
            object->timer = 0.0f;
            Copy(&data->from, &object->position);
            AddScaled(&data->to, &data->from, &object->forward, 0.213f);
            data->to.y -= 0.6f;
            func_193E60(object, 22);
            func_077408(object, 10, 0.1f, 0, 1, 0.0f);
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
        func_194E68(object);
        if (data->blend >= 1.0f) {
            object->position.y = data->ground - 0.6f;
            object->timer = 0.0f;
            data->blend = 0.0f;
            func_077408(object, 15, 0.1f, 0, 1, data->blend);
            func_193E60(object, 23);
        }
        break;
    }
    case 23:
        data->target = func_1965F8(object);
        PlaySound(object, D_00362248.value);
        func_16F290(data->spawner, object);
        UnlinkNode(data);
        object->flags |= 0x10;
        data->released = 1;
        break;
    case 30:
        PlaySound(object, D_00362264);
        /* fall through */
    case 32:
        func_076D68(object, 1);
        return;
    default:
        func_193E60(object, 2);
        break;
    }
    if (func_194AE0(object)) {
        float distance = 0.0f;
        Object *floor = func_194320(object, &distance);

        distance -= 0.2f;
        if (floor == 0) {
            StartFall(object, data);
            object->position.y -= data->fall_time * 0.015679998f;
            func_194E68(object);
            CheckFall(object, data);
        } else if (distance >= 0.2f) {
            StartFall(object, data);
            object->position.y -= Min(distance, data->fall_time * 0.015679998f);
            func_194E68(object);
            CheckFall(object, data);
        } else if (data->falling) {
            float height = data->ground - object->position.y;

            data->ground = 0.0f;
            data->fall_time = 0.0f;
            if (height > 1.55f) {
                object->position.y -= distance;
                func_194E68(object);
                func_193E60(object, 32);
                return;
            }
            if (GetKey(floor) == GetKey(object)) {
                PlaySound(object, D_00362250);
                func_192268(floor);
            } else if (GetKey(floor) == 0xBF4AB208) {
                func_1940C0(object, &floor->forward);
                data->ground = object->position.y;
            } else if (GetKey(floor) == 0xF3066045) {
                data->ground = object->position.y - 0.05f;
            }
            func_193E60(object, 27);
            data->falling = 0;
        } else if (!IsZero(distance) && distance < 0.2f) {
            object->position.y -= distance;
            func_194E68(object);
            if (GetKey(floor) != 0xF3066045)
                data->ground = object->position.y;
        } else if (floor && GetKey(floor) == 0xBF4AB208) {
            if (DistanceSquared(&object->position, &floor->position) < 0.25f)
                func_1940C0(object, &floor->forward);
            if (GetKey(floor) != 0xF3066045)
                data->ground = object->position.y;
        }
    }
}
