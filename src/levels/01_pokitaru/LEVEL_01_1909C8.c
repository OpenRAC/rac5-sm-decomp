/* RAC5 role
 * Symbol: func_1909C8
 * Name: ActivateElevator
 * Kind: descriptive
 * Subsystem: Moving platforms / Elevator
 * Confidence: high
 * Behavior: Checks that the path of the elevator has two points and that the
 *   elevator is not blocked, sets the step per frame from its travel time and
 *   puts it on the first path point, or on the second one when a stored
 *   checkpoint flag is set for one model kind. It looks up a record for its
 *   model kind in a table of five pairs, registers the collision node and
 *   restarts the wait timer of repeating elevators. Returns 1, or 0 when the
 *   path is not usable.
 * Evidence: The method table of the class Lvl3Elevator names this body
 *   activate. func_095570 files the node in the collision grid, func_081D90
 *   gives its bounds, and func_027408 and func_018F38 read the saved state and
 *   the checkpoint flag. The meaning of the records in D_00208738 is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1909C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1909C8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    unsigned char pad_18[8];
    int kind;
    unsigned char pad_24[0x10];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct {
    int link;
    unsigned char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    int backlink;
} Node;

typedef struct {
    int field_00;
    int field_04;
} KindRecord;

typedef struct {
    Node node;
    int field_18;
    KindRecord *record;
    unsigned char field_20;
} State;

typedef struct {
    void *field_00;
    Vec4 *points;
    unsigned char pad_08[0xC];
    unsigned short point_count;
} Path;

typedef struct {
    Path *path;
    float duration;
    float field_08;
    float step;
    unsigned char pad_10[4];
    float wait_time;
    unsigned char pad_18[8];
    float timer;
    unsigned char at_checkpoint;
    unsigned char pad_25;
    unsigned char field_26;
    unsigned char pad_27;
    unsigned char field_28;
    unsigned char repeats;
} Parameters;

struct Actor {
    unsigned char pad_00[0x30];
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    unsigned char field_46;
    unsigned char pad_47[0xD];
    Parameters *parameters;
    State *data;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[0xE];
    unsigned char field_76;
    unsigned char field_77;
};

typedef struct {
    int kind;
    int record;
} KindIndex;

typedef struct {
    unsigned char pad_00[0x68];
} Pool;

extern KindIndex D_002241D8[5];
extern KindRecord D_00208738[];
extern Pool D_0022F6F8[];

extern int func_027408(int offset, unsigned char mask);
extern int func_018F38(void *first, void *second, unsigned short *number, unsigned char *flag);
extern int func_081D90(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_095570(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void CopyPoint(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline int IsZero(float value)
{
    return __builtin_fabsf(value) <= 1e-5f;
}

static inline int IsWide(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(const Actor *actor)
{
    const ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = (actor->flags & 0x1420) | 1;
    unsigned int flags = base | 0x80;

    if (entry->option_0C == 0)
        flags = base;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Actor *actor, Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081D90(&low, &high, actor)) {
        int wide = IsWide(&low, &high);

        node->pool = wide;
        func_095570(&D_0022F6F8[wide], node, &low, &high, flags);
    }
}

static inline void InitNode(Node *node, Actor *actor)
{
    node->kind = 2;
    node->owner = actor;
    node->backlink = 0;
    node->link = 0;
}

long func_1909C8(Actor *actor)
{
    Parameters *parameters = actor->parameters;
    State *data = actor->data;
    unsigned int i;
    unsigned char stopped;
    int result;

    if (parameters->path == 0 || parameters->path->point_count != 2)
        return 0;
    if (parameters->field_28 != 0 && parameters->field_26 != 0) {
        result = 0;
    } else {
        parameters->field_08 = 0.0f;
        parameters->step = 1.0f / parameters->duration * 0.033333335f;
        if (actor->state != 2)
            CopyPoint(&actor->position, &parameters->path->points[0]);
        if (actor->model->entries[actor->model_index].kind == 0x2A6C81F8) {
            if (parameters->at_checkpoint != 0 && func_027408(0x1A, 0xFF) != 0) {
                unsigned char flag;

                if (func_018F38(0, 0, 0, &flag) != 0 && flag != 0) {
                    CopyPoint(&actor->position, &parameters->path->points[1]);
                    actor->state = 2;
                }
            }
        }
        data->record = 0;
        for (i = 0; i < 5; i++) {
            const KindIndex *index = &D_002241D8[i];

            if (index->kind == actor->model->entries[actor->model_index].kind) {
                data->record = &D_00208738[index->record];
                break;
            }
        }
        actor->field_77 = 0x32;
        actor->flags |= 0x1000;
        actor->field_76 = 0x3C;
        actor->field_46 = 1;
        InitNode(&data->node, actor);
        RegisterNode(actor, &data->node, NodeFlags(actor) | 0x2000);
        data->field_18 = 0;
        data->field_20 = 0;
        stopped = IsZero(parameters->timer);
        if (stopped && parameters->repeats != 0)
            parameters->timer = parameters->wait_time;
        result = 1;
    }
    return result;
}
