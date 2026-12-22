/* RAC5 role
 * Symbol: func_168B80
 * Name: ActivateClankBot
 * Kind: descriptive
 * Subsystem: Moby classes / ClankBot
 * Confidence: high
 * Behavior: Activate callback of the Clank bot. It turns three stored
 *   offsets into object pointers and returns 0 when one is missing. It then
 *   copies the start position, scales the model to 0.3, installs func_169690
 *   as an update hook, binds the bot to a path of the second linked object,
 *   clears the bot's state and enters its box into the coarse or the fine
 *   collision grid. When a recorded event is set and the stored progress value
 *   is high enough, it starts directly in mode 0x19. It returns 1.
 * Evidence: The function is the activate slot of the ClankBot class. Offsets
 *   are added to the resource base D_0021BD54; func_088610 gives the bounding
 *   box and func_09BC40 inserts the node into one of the two grids at
 *   D_00246BF8; func_0199C0 reads the stored state. The meaning of the bit
 *   field written into D_0021C520 is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x168B80; one complete USA placement
 */

/* LEVEL_02.REL:0x168B80 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x10];
    float scale;
    char pad_2C[8];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Object *object);
} Hooks;

typedef struct {
    Vec3 position;
    unsigned int color;
    int linked[3];
    int w1C;
    char attachment[0x3E];
    unsigned char event_bit;
    unsigned char event_threshold;
} Params;

typedef struct {
    int next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
} Node;

typedef struct {
    const void *table;
    Node node;
    char pad_1C[0x44];
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    unsigned char index;
    unsigned char mode;
    char pad_46[2];
    Hooks *hooks;
    char pad_4C[8];
    Params *params;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[4];
    unsigned int color;
    char pad_70[6];
    unsigned char timer_76;
    unsigned char timer_77;
    unsigned int status;
};

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct Mat_018F38 Matrix;

extern int D_0021BD54;
extern const char D_00234AB0[];
extern char D_0024C650[];
extern Grid D_00246BF8[];
extern unsigned int D_0021C520;
extern unsigned int D_002AF2DC;

extern void *memset(void *, int, unsigned int);
extern void func_169690(Object *object);
extern void func_1698B8(Object *object, int old_mode, int new_mode);
extern int func_033C80(void *attachment, Object *object, State *target, unsigned char kind);
extern int func_088610(Vec4 *, Vec4 *, Object *);
extern void func_09BC40(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);
extern int func_027BF0(int offset, unsigned char mask);
extern int func_0199C0(Matrix *first, Matrix *second, unsigned short *selector, unsigned char *info);
extern int func_03D480(char *object);
extern void func_169208(Object *object, int mode);

static __inline__ int ResolveObject(int *offset)
{
    int address;

    if (*offset == 0) {
        return 0;
    }
    address = D_0021BD54 + *offset;
    if (((Object *)address)->model == 0) {
        *offset = 0;
        return 0;
    }
    *offset = address;
    return 1;
}

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->kind = kind;
    node->owner = owner;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int flags;
    unsigned int base = object->flags & 0x1420;
    unsigned int visible = base | 1;
    unsigned int hidden = base | 0x81;

    flags = entry->flag_0C != 0 ? hidden : visible;
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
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

    if (func_088610(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_09BC40(&D_00246BF8[far], node, &low, &high, flags);
    }
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_168B80(Object *object)
{
    Params *params = object->params;
    State *state;
    Object *second;

    if (!ResolveObject(&params->linked[0])) {
        return 0;
    }
    if (!ResolveObject(&params->linked[1])) {
        return 0;
    }
    if (!ResolveObject(&params->linked[2])) {
        return 0;
    }
    object->mode = 0;
    params->w1C = 0;
    Copy(&params->position, &object->position);
    object->model->entries[object->index].scale = 0.3f;
    object->hooks->update = func_169690;
    func_1698B8(object, 3, 0);
    object->timer_76 = 0x20;
    object->timer_77 = 0x20;
    second = (Object *)params->linked[1];
    func_033C80(params->attachment, object, second->state, ((unsigned char *)second->params)[0x28]);
    params->color = 0xCC00FFFF;
    memset(object->state, 0, sizeof(State));
    state = object->state;
    state->table = D_00234AB0;
    object->flags |= 0x1000;
    InitNode(&state->node, object, 2);
    AddNode(&state->node, NodeFlags(object) | 0x10);
    object->color = 0x88888888;
    object->status = (object->status & 0xFFF0FFFF) | 0x20000;
    if (func_027BF0(0x18, 1 << params->event_bit) != 0) {
        unsigned char event;

        if (func_0199C0(0, 0, 0, &event) != 0 && event >= params->event_threshold
            && (unsigned char)func_03D480(D_0024C650)) {
            func_169208(object, 0);
            func_1698B8(object, object->mode, 0x19);
        }
    }
    D_0021C520 = (D_0021C520 & 0xF800FFFF) | (D_002AF2DC << 16);
    return 1;
}
