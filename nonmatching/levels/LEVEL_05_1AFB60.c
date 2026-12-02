/* USA LEVEL_05.REL:0x1AFB60. Advances either direction of an object
 * transition and refreshes its grid bounds as the object moves.
 * Measured pinned at 1292 of 1552 bytes, with 371 differing words from +0x4.
 * Revisit the state-specific endpoint, bounds and unlink paths.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 closed_00;
    Vec4 open_10;
} Endpoints;

typedef struct {
    char pad_00[4];
    Endpoints *endpoints_04;
} Link;

typedef struct {
    Link *link_00;
    float speed_04;
} Params;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries_04;
    char pad_08[0x37];
    unsigned char select_3F;
} Model;

typedef struct Object Object;
typedef struct Node Node;

struct Node {
    Node *next_00;
    char pad_04[0x0B];
    unsigned char far_0F;
    Object *owner_10;
    Node *prev_14;
};

struct Object {
    char pad_00[0x30];
    Vec3 position_30;
    char pad_3C[4];
    Model *model_40;
    unsigned char index_44;
    unsigned char mode_45;
    char pad_46[0x0E];
    Params *params_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float progress_70;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Grid D_0021B3F8[];
extern int func_07F460(Vec4 *, Vec4 *, Object *);
extern void func_092C68(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ float Interpolate(float start, float end, float t)
{
    float squared;
    float weight;

    if (t <= 0.0001f) {
        return start;
    }
    if (0.999f <= t) {
        return end;
    }
    squared = t * t;
    weight = (squared * -2.0f) * t + squared * 3.0f;
    return (end - start) * weight + start;
}

static __inline__ void Position(Object *object, Endpoints *ends, float t)
{
    object->position_30.x = Interpolate(ends->closed_00.x, ends->open_10.x, t);
    object->position_30.y = Interpolate(ends->closed_00.y, ends->open_10.y, t);
    object->position_30.z = Interpolate(ends->closed_00.z, ends->open_10.z, t);
}

static __inline__ unsigned int GridFlags(Object *object)
{
    ModelEntry *entry = &object->model_40->entries_04[object->index_44];
    unsigned int base = object->flags_64 & 0x1420;
    unsigned int flags = entry->flag_0C ? base | 0x81 : base | 1;

    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model_40->select_3F == 1) {
        flags |= 0x800;
    }
    if (object->flags_64 & 8) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void Unlink(Node *node)
{
    if (node->prev_14 != 0) {
        node->prev_14->next_00 = node->next_00;
        if (node->next_00 != 0) {
            node->next_00->prev_14 = node->prev_14;
        }
        node->prev_14 = 0;
    }
}

void func_1AFB60(Object *object, float step)
{
    Params *params = object->params_54;
    Node *node = object->node_58;
    unsigned int flags;
    float dx;
    float dz;
    int far;
    Vec4 lower;
    Vec4 upper;

    if (object->mode_45 == 5) {
        object->progress_70 += params->speed_04;
        if (object->progress_70 > 1.0f) {
            object->progress_70 = 1.0f;
        }
        Position(object, params->link_00->endpoints_04, object->progress_70);
        if (object->progress_70 == 1.0f) {
            object->mode_45 = 3;
        }
        flags = GridFlags(object);
        if (!func_07F460(&lower, &upper, node->owner_10)) {
            Unlink(node);
            return;
        }
    } else if (object->mode_45 == 6) {
        object->progress_70 -= params->speed_04;
        if (object->progress_70 < 0.0f) {
            object->progress_70 = 0.0f;
        }
        Position(object, params->link_00->endpoints_04, object->progress_70);
        if (object->progress_70 == 0.0f) {
            object->mode_45 = 4;
        }
        flags = GridFlags(object);
        if (!func_07F460(&lower, &upper, node->owner_10)) {
            Unlink(node);
            return;
        }
    } else {
        return;
    }
    dx = upper.x - lower.x;
    dz = upper.z - lower.z;
    far = dx > 8.0f || dz > 8.0f;
    Unlink(node);
    node->far_0F = far;
    func_092C68(&D_0021B3F8[far], node, &lower, &upper, flags);
}
