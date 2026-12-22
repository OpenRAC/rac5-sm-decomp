/* RAC5 role
 * Symbol: func_1A1508
 * Name: UpdateExpandableBridge
 * Kind: descriptive
 * Subsystem: Moby classes / Level02ExpandableBridge
 * Confidence: high
 * Behavior: Per-frame update of the expandable bridge of Ryllus. While its
 *   charge has reached a threshold the bridge slides out along its forward
 *   axis, with a speed that a spring brings to a constant value; when the
 *   charge drops it slides back. At full length it tells its owner that this
 *   part is in place, then it rises by 0.246 along its up axis and stops. Mode
 *   6 puts it into the final place at once. Each movement updates its place in
 *   the visibility grid, and the hero is moved along when he stands on the
 *   bridge.
 * Evidence: The class table names this slot Level02ExpandableBridge::update.
 *   func_1A2028 is the test of the charge at 0x70 against the threshold,
 *   func_1A2058 stops the sound of the bridge and func_088610 computes the
 *   bounds of the object. D_0024C650 is the hero of the level: its field 0x334
 *   holds the object he stands on and the vector at 0xAA4 receives the
 *   movement.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A1508; one complete USA placement
 */

/* LEVEL_02.REL:0x1A1508 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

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
    struct Node **link;
} Node;

typedef struct {
    char pad00[0x6B0];
    unsigned char active[1];
} OwnerState;

typedef struct {
    char pad00[0x58];
    OwnerState *state;
} Owner;

typedef struct {
    float threshold;
    float length;
    float extension;
    Owner *owner;
    float speed;
    float acceleration;
    int sound;
    unsigned char slot;
} Config;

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
    Node *node;
    void *target;
    char pad60[4];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    float charge;
};

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad000[0x334];
    Object *ground;
    char pad338[0xAA4 - 0x338];
    Vec3 position;
} Hero;

extern float D_00203F1C;
extern Pool D_00246BF8[];
extern Hero D_0024C650;

extern void func_028F20(void *target);
extern int func_088610(Vec4 *low, Vec4 *high, Object *object);
extern void func_09BC40(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_1A2028(Object *object);
extern void func_1A2050(void);
extern void func_1A2058(Object *object);

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float *speed, float target, float stiffness, float damping, float limit)
{
    int most = 2;
    int wanted = (int)(D_00203F1C * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *speed = (target - *value) * stiffness - *speed * damping;
            if (*speed > limit)
                *speed = limit;
            else if (*speed < -limit)
                *speed = -limit;
            *value += *speed;
        } while (--steps != 0);
    }
}

static __inline__ void Scale(Vec3 *out, const Vec4 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void AddTo(Vec4 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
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

static __inline__ void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static __inline__ void Relink(Node *node, int far, Vec4 *low, Vec4 *high, unsigned int flags)
{
    int index = far;

    Unlink(node);
    node->far = far;
    func_09BC40(&D_00246BF8[index], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        Relink(node, far, &low, &high, flags);
    } else {
        Unlink(node);
    }
}

static __inline__ void SetActive(Owner *owner, int slot, int active)
{
    owner->state->active[slot] = active;
}

static __inline__ void CarryHero(Object *object, const Vec3 *move)
{
    Hero *hero = &D_0024C650;

    if (hero->ground == object)
        Add(&hero->position, &hero->position, move);
}

void func_1A1508(Object *object)
{
    Node *node = object->node;

    if (object->mode == 0) {
        if (func_1A2028(object)) {
            object->mode = 1;
            ((void (*)(Object *object))func_1A2050)(object);
        }
    } else if (object->mode == 1) {
        if (!func_1A2028(object)) {
            object->mode = 5;
        } else {
            Config *config = object->config;
            Vec3 move;
            float distance;

            Spring(&config->speed, &config->acceleration, 1.0f / 30.0f, 0.1f, 0.2f, 10000.0f);
            distance = config->speed;
            config->extension += distance;
            if (config->extension >= config->length) {
                distance += config->length - config->extension;
                config->extension = 0.0f;
                object->mode = 3;
                config->speed = 0.0f;
                config->acceleration = 0.0f;
                SetActive(config->owner, config->slot, 1);
            }
            Scale(&move, &object->forward, distance);
            AddTo(&object->position, &move);
            MoveNode(node, NodeFlags(object));
            CarryHero(object, &move);
        }
    } else if (object->mode == 2) {
        if (!func_1A2028(object)) {
            object->mode = 5;
            SetActive(object->config->owner, object->config->slot, 0);
        }
    } else if (object->mode == 5) {
        if (func_1A2028(object)) {
            object->mode = 1;
        } else {
            Config *config = object->config;
            Vec3 move;
            float distance;

            Spring(&config->speed, &config->acceleration, -1.0f / 30.0f, 0.1f, 0.2f, 10000.0f);
            distance = config->speed;
            config->extension += distance;
            if (config->extension <= 0.0f) {
                distance -= config->extension;
                config->extension = 0.0f;
                object->mode = 0;
                func_1A2058(object);
                config->speed = 0.0f;
                config->acceleration = 0.0f;
            }
            Scale(&move, &object->forward, distance);
            AddTo(&object->position, &move);
            MoveNode(node, NodeFlags(object));
            CarryHero(object, &move);
        }
    } else if (object->mode == 3) {
        {
            Config *config = object->config;
            Vec3 move;
            float distance;

            Spring(&config->speed, &config->acceleration, 1.0f / 60.0f, 0.1f, 0.2f, 10000.0f);
            distance = config->speed;
            config->extension += distance;
            if (config->extension >= 0.246f) {
                distance += 0.246f - config->extension;
                config->extension = 0.246f;
                object->mode = 4;
                func_028F20(object->target);
                func_1A2058(object);
                config->speed = 0.0f;
                config->acceleration = 0.0f;
            }
            Scale(&move, &object->up, distance);
            AddTo(&object->position, &move);
            MoveNode(node, NodeFlags(object));
            CarryHero(object, &move);
        }
    } else if (object->mode == 4) {
        /* fully extended */
    } else if (object->mode == 6) {
        Config *config = object->config;

        AddScaled(&object->position, &object->forward, config->length);
        AddScaled(&object->position, &object->up, 0.246f);
        object->mode = 4;
        if (config->owner)
            SetActive(config->owner, config->slot, 1);
        MoveNode(node, NodeFlags(object));
    }
}
