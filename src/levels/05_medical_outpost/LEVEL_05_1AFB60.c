/* RAC5 role
 * Symbol: func_1AFB60
 * Name: UpdateStupidDoor
 * Kind: descriptive
 * Subsystem: Mobys / Doors
 * Confidence: high
 * Behavior: Moves a door between its closed and open points. In mode 5 the
 *   progress grows by the door speed up to 1 and the mode becomes 3; in mode 6
 *   it falls to 0 and the mode becomes 4. The position is eased between the
 *   two points, and the door's box is measured again and moved to the near or
 *   far collision grid, or taken out when it has no box.
 * Evidence: It is the update callback of the StupidDoor class. func_07F460
 *   fills the low and high corners, and func_092C68 is the insertion into the
 *   collision grid at D_0021B3F8. The modes are only compared and stored here,
 *   so their names are not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AFB60; one complete USA placement
 */

/* LEVEL_05.REL:0x1AFB60 */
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
    unsigned char kind_3F;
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
    Vec4 position_30;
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

extern int func_07F460(Vec4 *low, Vec4 *high, Object *owner);
extern void func_092C68(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

/* Eases from one value to another with a smooth start and end. */
static __inline__ float Ease(float *from, float *to, float t)
{
    float square;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

static __inline__ void EaseVector(Vec4 *out, Vec4 *from, Vec4 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->y = Ease(&from->y, &to->y, t);
    out->z = Ease(&from->z, &to->z, t);
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model_40->entries_04[object->index_44];
    unsigned int flags;
    unsigned int base = object->flags_64 & 0x1420;

    flags = base | 1;
    if (entry->flag_0C != 0) {
        flags |= 0x80;
    }
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model_40->kind_3F == 1) {
        flags |= 0x800;
    }
    if ((object->flags_64 >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->prev_14) {
        node->prev_14->next_00 = node->next_00;
        if (node->next_00) {
            node->next_00->prev_14 = node->prev_14;
        }
        node->prev_14 = 0;
    }
}

static __inline__ void InsertNode(Node *node, Vec4 *low, Vec4 *high, int far, unsigned int flags)
{
    Unlink(node);
    node->far_0F = far;
    func_092C68(&D_0021B3F8[far], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, node->owner_10) != 0) {
        InsertNode(node, &low, &high, IsFar(&low, &high), flags);
    } else {
        Unlink(node);
    }
}

void func_1AFB60(Object *object)
{
    Params *params = object->params_54;
    Node *node = object->node_58;
    Endpoints *ends;

    if (object->mode_45 == 5) {
        object->progress_70 += params->speed_04;
        if (object->progress_70 > 1.0f) {
            object->progress_70 = 1.0f;
        }
        ends = params->link_00->endpoints_04;
        EaseVector(&object->position_30, &ends->closed_00, &ends->open_10, object->progress_70);
        if (object->progress_70 == 1.0f) {
            object->mode_45 = 3;
        }
        MoveNode(node, NodeFlags(object));
    } else if (object->mode_45 == 6) {
        object->progress_70 -= params->speed_04;
        if (object->progress_70 < 0.0f) {
            object->progress_70 = 0.0f;
        }
        ends = params->link_00->endpoints_04;
        EaseVector(&object->position_30, &ends->closed_00, &ends->open_10, object->progress_70);
        if (object->progress_70 == 0.0f) {
            object->mode_45 = 4;
        }
        MoveNode(node, NodeFlags(object));
    }
}
