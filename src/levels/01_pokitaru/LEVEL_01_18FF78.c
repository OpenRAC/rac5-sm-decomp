/* RAC5 role
 * Symbol: func_18FF78
 * Name: LunaNpcJumpStep
 * Kind: descriptive
 * Subsystem: Actors / Luna character
 * Confidence: high
 * Behavior: Runs one frame of a jump. It counts the frame counter down,
 *   starts the next motion when motion 10 has ended, moves the object along
 *   its planar direction, applies gravity to the rise speed and the height,
 *   turns the object toward the movement and moves its node to the grid that
 *   fits its size. When the counter reaches 0 it releases up to eight
 *   particles, runs the ground placement and changes the state to 16.
 * Evidence: LEVEL_01:0x18F158 computes the direction, rise speed, gravity
 *   and frame count that this body uses, with the same step of 0.26666668. The
 *   body lies among the slots of the class LunaNPC. func_081D90 returns the
 *   bounds and func_095570 inserts the node, and func_18EBB0 changes the state
 *   of the object. What func_032800 does with the configuration and the
 *   position is inferred.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18FF78; one complete USA placement
 */

/* LEVEL_01.REL:0x18FF78 */
typedef struct Object Object;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Node Node;
struct Node {
    Node *next;
    char pad04[0xB];
    unsigned char wide;
    Object *owner;
    Node **link;
};

typedef struct {
    char pad00[0xC];
    unsigned int options[3];
    char pad18[0x1C];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x37];
    unsigned char variation;
} Model;

typedef struct {
    char pad00[0x10];
    float turn_x;
    float turn_z;
} Config;

typedef struct {
    void *record;
} ParticleSlot;

typedef struct {
    char pad000[0x450];
    Node node;
    ParticleSlot particles[8];
    Vec2 direction;
    float rise;
    char pad494[4];
    float gravity;
    char pad49C[4];
    int frames;
    char pad4A4[0x56];
    unsigned char particles_active;
} State;

struct Object {
    Vec4 rows[3];
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Grid;

extern float D_00223E3C[];
extern Grid D_0022F6F8[];
extern ParticleSlot D_001F6398;

extern int func_07CE40(Object *object);
extern int func_07CAB8(Object *object, int layer);
extern void func_07CD28(Object *object, unsigned int motion, float blend, int a, int b, float start);
extern void func_013878(Object *object, float *turn_x, float *turn_z, Vec4 *target, float *settings);
extern int func_081D90(Vec4 *low, Vec4 *high, Object *owner);
extern void func_095570(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_097840(void *particle);
extern void func_032800(Config *config, Vec4 *position);
extern void func_18EBB0(Object *object, unsigned char from, unsigned char to);

static __inline__ void MovePlanar(Vec4 *position, const Vec2 *direction, float distance)
{
    position->x += direction->x * distance;
    position->z += direction->y * distance;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelPart *part = &object->model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->options[0] == 0)
        flags = plain;
    if (part->options[1] != 0)
        flags |= 0x100;
    if (part->options[2] != 0)
        flags |= 0x200;
    if (object->model->variation == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsWide(Vec4 *low, Vec4 *high)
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

static __inline__ void Relink(Node *node, int wide, Vec4 *low, Vec4 *high, unsigned int flags)
{
    int index = wide;

    Unlink(node);
    node->wide = wide;
    func_095570(&D_0022F6F8[index], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081D90(&low, &high, node->owner)) {
        int wide = IsWide(&low, &high);

        Relink(node, wide, &low, &high, flags);
    } else {
        Unlink(node);
    }
}

static __inline__ void Release(ParticleSlot *slot)
{
    if (slot->record == D_001F6398.record)
        D_001F6398.record = 0;
    else
        func_097840(slot->record);
    slot->record = 0;
}

static __inline__ void SetPlanar(Vec4 *v, float x, float z)
{
    v->x = x;
    v->y = 0.0f;
    v->z = z;
    v->w = 0.0f;
}

void func_18FF78(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    Vec4 target;
    float rise;
    unsigned int i;

    state->frames--;
    if (func_07CE40(object) == 10) {
        if (func_07CAB8(object, 0))
            func_07CD28(object, 11, 0.15f, 0, 1, 0.0f);
    }
    MovePlanar(&object->position, &state->direction, 0.26666668f);
    rise = state->rise;
    state->rise = rise + state->gravity;
    object->position.y += (state->rise + rise) * 0.5f;
    SetPlanar(&target, state->direction.x, state->direction.y);
    func_013878(object, &config->turn_x, &config->turn_z, &target, D_00223E3C);
    MoveNode(&state->node, NodeFlags(object) | 0x10);
    if (state->frames == 0) {
        for (i = 0; i < 8; i++) {
            ParticleSlot *slots = state->particles;
            ParticleSlot *slot = &state->particles[i];

            if (slot->record) {
                Release(slot);
                slots[i].record = 0;
            }
        }
        state->particles_active = 0;
        func_032800(config, &object->position);
        func_18EBB0(object, object->mode, 16);
    }
}
