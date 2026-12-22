/* RAC5 role
 * Symbol: func_143A00
 * Name: ActivateAirRaceVent
 * Kind: descriptive
 * Subsystem: Moby / AirRaceVent
 * Confidence: high
 * Behavior: Activates a vent of the air race. It returns -1 when the current
 *   number of the race is not in the mask of the vent. Otherwise it registers
 *   the vent with the grid of visible objects, converts the forces to values
 *   for each frame, and computes two boxes along the forward axis, an inner
 *   one with the configured radius and length and a wider outer one. It takes
 *   an entry of the shared animation table for the ratio of the radius to the
 *   size, converts the times to frames and starts the cycle in the phase given
 *   by the configuration.
 * Evidence: The class table names this slot AirRaceVent::activate.
 *   func_17DFA8 returns one bit of the mask, func_144600 finds an entry of the
 *   six-entry table that the level setup of the class allocates, and
 *   func_144420 is the state change of the class (3 while the vent blows, 1 or
 *   2 while it rests). The names of the rise and drag fields are guesses.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x143A00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x143A00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Pool Pool;

typedef struct {
    char pad00[0xC];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x3F - 0x08];
    unsigned char kind;
} Model;

typedef struct Node {
    struct Node *next;
    char pad04[0xE - 0x04];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
} Node;

typedef struct {
    float rise;
    float drag;
    float radius;
    float length;
    float off_time;
    float on_time;
    float phase;
    unsigned char mask;
    unsigned char idle;
} Config;

typedef struct {
    Vec3 inner_right;
    Vec3 inner_up;
    Vec3 inner_forward;
    Vec3 inner_center;
    Vec3 outer_right;
    Vec3 outer_up;
    Vec3 outer_forward;
    Vec3 outer_center;
    char pad60[4];
    float size;
    int animation;
    Vec3 direction;
    unsigned char inside;
    char pad79[3];
    Node node;
    int effect;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char entry;
    unsigned char mode;
    char pad46[0x54 - 0x46];
    Config *config;
    State *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    float timer;
};

struct Pool {
    char pad00[0x68];
};

extern Pool D_001FCB78[];

extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern int func_078CC8(Vec4 *low, Vec4 *high, Object *object);
extern void func_08AF90(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_144420(Object *object, unsigned char previous, unsigned char mode);
extern int func_144600(float scale);
extern int func_17DFA8(unsigned int mask);

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->owner = owner;
    node->kind = kind;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->entry];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag_0C != 0)
        flags = base | 0x81;
    if (entry->flag_10 != 0)
        flags |= 0x100;
    if (entry->flag_14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void AddNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_078CC8(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_08AF90(&D_001FCB78[far], node, &low, &high, flags);
    }
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void ScaleToLength(Vec3 *out, const Vec3 *a, float length)
{
    float scale = length / Sqrt(Dot(a, a));

    Scale(out, scale, a);
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *a)
{
    float scale = 1.0f / Sqrt(Dot(a, a));

    Scale(out, scale, a);
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void SetMode(Object *object, unsigned char mode)
{
    func_144420(object, object->mode, mode);
}

static __inline__ void AtLeast(float *value, float low)
{
    if (*value < low)
        *value = low;
}

int func_143A00(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    float length;

    if (!func_17DFA8(config->mask)) {
        state->node.link = 0;
        return -1;
    }
    InitNode(&state->node, object, 2);
    if (object->model->entries[object->entry].flag_14 != 0
        || object->model->entries[object->entry].flag_0C != 0)
        AddNode(&state->node, NodeFlags(object));
    state->effect = 0;
    config->rise = config->rise * (1.0f / 30.0f) * (1.0f / 30.0f);
    config->drag = config->drag * (1.0f / 30.0f) * (1.0f / 30.0f);
    AtLeast(&config->length, 0.5f);
    length = Length((Vec3 *)&object->forward);
    state->size = length * 1.4f - 0.35f;
    AtLeast(&config->radius, state->size);
    Normalize(&state->direction, (Vec3 *)&object->forward);
    ScaleToLength(&state->inner_right, (Vec3 *)&object->right, config->radius);
    ScaleToLength(&state->inner_up, (Vec3 *)&object->up, config->radius);
    ScaleToLength(&state->inner_forward, (Vec3 *)&object->forward, config->length * 0.5f);
    ScaleToLength(&state->inner_center, (Vec3 *)&object->forward, 1.5f);
    AddTo(&state->inner_center, (Vec3 *)&object->position);
    AddTo(&state->inner_center, &state->inner_forward);
    ScaleToLength(&state->outer_right, (Vec3 *)&object->right, config->radius + 0.7f);
    ScaleToLength(&state->outer_up, (Vec3 *)&object->up, config->radius + 0.7f);
    ScaleToLength(&state->outer_forward, (Vec3 *)&object->forward, config->length * 0.7f * 0.5f);
    ScaleToLength(&state->outer_center, (Vec3 *)&object->forward, 1.5f);
    AddTo(&state->outer_center, (Vec3 *)&object->position);
    AddTo(&state->outer_center, &state->outer_forward);
    state->animation = func_144600(config->radius / state->size);
    config->on_time *= 30.0f;
    config->off_time *= 30.0f;
    config->phase *= 30.0f;
    config->phase = fmodf(config->phase, config->on_time + config->off_time);
    if (config->phase > 0.0f) {
        if (config->phase < config->on_time) {
            func_144420(object, object->mode, 3);
            object->timer = config->phase;
        } else if (config->phase > config->on_time) {
            SetMode(object, config->idle ? 1 : 2);
            object->timer = config->phase - config->on_time;
        }
    } else {
        SetMode(object, config->idle ? 1 : 2);
    }
    state->inside = 0;
    return 1;
}
