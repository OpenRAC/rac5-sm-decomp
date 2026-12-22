/* RAC5 role
 * Symbol: func_184F40
 * Name: CreateRandomAttachment
 * Kind: descriptive
 * Subsystem: Effects / Attachments
 * Confidence: medium
 * Behavior: Creates one of two object variants at random and falls back to
 *   the other variant when the first cannot be created. The new object
 *   remembers its creator and duration, is attached to the target object when
 *   that has the allowed class flag and an unscaled frame, is entered in the
 *   world grid when it has bounds, and is scaled to a tenth of its size.
 *   Returns the object, or 0.
 * Evidence: Model lookup by hash in D_001F0890 and func_078FF0; func_11F898
 *   and func_121120 store the frame of the object relative to the target;
 *   func_07E810 and func_091CC8 give the bounds and insert the node in one of
 *   the two grids of D_00216E78. What the object represents in the game is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x184F40; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x184F40 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Model;

typedef struct {
    char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    char pad00[0x0C];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ClassData;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    ClassData *data;
    char pad14[0x2B];
    unsigned char kind;
} Class;

typedef struct Object Object;

typedef struct Node Node;
struct Node {
    Node *next;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    Node **link;
};

typedef struct {
    Object *target;
    Vec4 frame[3];
    char relative[0x30];
} Attachment;

typedef struct {
    void *creator;
    Node node;
    float scale;
    float duration;
    int variant;
    Attachment attachment;
    unsigned char finished;
} State;

struct Object {
    Matrix matrix;
    Class *model;
    unsigned char index;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float range;
};

typedef struct {
    char pad00[0x68];
} Grid;

extern ModelTable *D_001F0890;
extern Grid D_00216E78[];

extern int rand(void);
extern Object *func_078FF0(Model *model, unsigned int variant, Matrix *matrix, int alpha);
extern void func_11D030(Vec4 *out, Matrix *matrix);
extern void func_11F898(Matrix *out, Matrix *matrix, int mode);
extern void func_121120(void *out, Object *object, Matrix *matrix);
extern int func_07E810(Vec4 *low, Vec4 *high, Object *object);
extern void func_091CC8(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int CoinToss(void)
{
    return (rand() >> 30) != 0;
}

static __inline__ Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001F0890->count; i++) {
        if (D_001F0890->models[i].hash == hash)
            return &D_001F0890->models[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int variant, Matrix *matrix)
{
    Model *model = FindModel(0x702127E9);

    if (model == 0)
        return 0;
    return func_078FF0(model, variant, matrix, 0xFF);
}

static __inline__ int IsUnit(const Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.00001f;
}

static __inline__ void Attach(State *state, Object *object, Object *target)
{
    if (target && (target->model->data->flags & 8) && (unsigned char)IsUnit(&target->matrix.right) && (unsigned char)IsUnit(&target->matrix.up)
        && (unsigned char)IsUnit(&target->matrix.forward)) {
        Matrix inverse;

        state->attachment.target = target;
        func_11D030(state->attachment.frame, &target->matrix);
        func_11F898(&inverse, &state->attachment.target->matrix, 0);
        func_121120(state->attachment.relative, object, &inverse);
    } else {
        state->attachment.target = 0;
    }
}

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->owner = owner;
    node->kind = kind;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag0C == 0) {
        flags = plain;
    }
    if (entry->flag10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag14 != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if ((object->flags >> 3) & 1) {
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

static __inline__ void AddNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07E810(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_091CC8(&D_00216E78[far], node, &low, &high, flags);
    }
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

Object *func_184F40(void *creator, Matrix *matrix, Object *target, float duration)
{
    int first = CoinToss();
    Object *object;
    State *state;

    object = Create(first ? 0x702127E9 : 0xC373C5F6, matrix);
    if (object == 0)
        object = Create(first ? 0xC373C5F6 : 0x702127E9, matrix);
    if (object) {
        state = object->state;
        state->creator = creator;
        Attach(state, object, target);
        state->duration = duration;
        state->finished = 0;
        state->scale = 0.1f;
        state->variant = CoinToss() ? 1 : 2;
        object->range = 105.0f;
        InitNode(&state->node, object, 2);
        AddNode(&state->node, NodeFlags(object) | 0x10);
        Scale(&object->matrix.up, state->scale);
        Scale(&object->matrix.right, state->scale);
        Scale(&object->matrix.forward, state->scale);
    }
    return object;
}
