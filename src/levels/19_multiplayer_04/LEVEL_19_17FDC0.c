/* RAC5 role
 * Symbol: func_17FDC0
 * Name: RegisterCenteredProxy
 * Kind: descriptive
 * Subsystem: Collision / Spatial grid
 * Confidence: medium
 * Behavior: Prepares a grid node for an object: owner, kind 2 and cleared
 *   links. It projects a fixed extent through the object's three axes, centres
 *   the box half an up vector below the object position, builds the flag word
 *   from the object flags, the model entry and the class mode, and files the
 *   node in the first grid.
 * Evidence: func_0FBA70 projects extents through absolute basis vectors and
 *   func_086608 is the accepted insertion into a grid of D_001DE578. The flag
 *   tests are the same as in another accepted registration function. The two
 *   bytes set to 0x40 at 0x76 and 0x77 are not explained.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x17FDC0; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x17FDC0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int w_0C;
    int w_10;
    int w_14;
    char pad_18[0x1C];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[0x37];
    unsigned char mode;
} Config;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Config *config;
    unsigned char model;
    char pad_45[0x64 - 0x45];
    unsigned int flags;
    char pad_68[0x76 - 0x68];
    unsigned char b_76;
    unsigned char b_77;
} Object;

typedef struct Node {
    struct Node *next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Node **link;
} Node;

typedef struct {
    char pad_00[0x68];
} Grid;

extern Vec4 D_001D9498;
extern Grid D_001DE578[];

extern void func_17FB58(void);
extern void func_17FC38(Model *model);
extern void func_0FBA70(Vec4 *out, const Vec4 *extent, const Vec4 *right, const Vec4 *up, const Vec4 *forward);
extern void func_086608(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ Model *GetModel(Object *o)
{
    return &o->config->models[o->model];
}

static __inline__ void ProjectExtent(Vec4 *out, const Vec4 *extent, const Vec4 *right, const Vec4 *up, const Vec4 *forward)
{
    func_0FBA70(out, extent, right, up, forward);
}

static __inline__ unsigned int GridFlags(Object *o)
{
    Model *model = GetModel(o);
    unsigned int base = o->flags & 0x1420;
    unsigned int open = base | 1;
    unsigned int solid = base | 0x81;
    unsigned int flags = model->w_0C != 0 ? solid : open;

    if (model->w_10 != 0)
        flags |= 0x100;
    if (model->w_14 != 0)
        flags |= 0x200;
    if (o->config->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

void func_17FDC0(Object *o, Node *node)
{
    Vec4 low;
    Vec4 high;
    Vec4 extent;
    Vec4 center;
    unsigned int flags;

    func_17FB58();
    func_17FC38(GetModel(o));
    o->b_77 = o->b_76 = 0x40;
    node->owner = o;
    node->link = 0;
    node->next = 0;
    node->kind = 2;
    ProjectExtent(&extent, &D_001D9498, &o->right, &o->up, &o->forward);
    AddScaled(&center, &o->position, &o->up, -0.5f);
    Sub(&low, &center, &extent);
    Add(&high, &center, &extent);
    flags = GridFlags(o);
    node->far = 0;
    func_086608(&D_001DE578[0], node, &low, &high, flags);
}
