/* RAC5 role
 * Symbol: func_156B20
 * Name: ActivateLinkedObject
 * Kind: inferred
 * Subsystem: Objects / Activation
 * Confidence: medium
 * Behavior: Turns the stored offset of a linked record into a pointer, or
 *   clears it when that record is not valid, and claims one of its twelve
 *   slots for the object with func_157D30. It then sets up the object's proxy
 *   node with kind 2, builds the flag word from the object flags, the model
 *   entry and the class mode, and registers the node with the near or far pool
 *   when func_081B70 yields bounds. Object flag 0x10 is set and the result is
 *   always 1.
 * Evidence: func_157D30 is the accepted slot claim, and the flag word
 *   follows the same tests as the accepted LEVEL_03_1A8AF0. What the linked
 *   record stands for is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x156B20; one complete USA placement
 */

/* LEVEL_03.REL:0x156B20 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int solid;
    int second;
    int third;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char mode;
} ClassInfo;

typedef struct Object Object;

typedef struct Node {
    struct Node *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Node **prev;
} Node;

typedef struct {
    char pad00[0x40];
    int valid;
} Link;

typedef struct {
    int link;
    unsigned char separate;
} State;

struct Object {
    char pad00[0x40];
    ClassInfo *cls;
    unsigned char model;
    char pad45[0x54 - 0x45];
    State *state;
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern char *D_0021F414;
extern Pool D_0024A578[];

extern int func_157D30(void *owner, Object *o, int value);
extern int func_081B70(void *a, void *b, void *c);
extern void func_0951A0(Pool *pool, Node *node, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ int ProbeBounds(Vec4 *lo, Vec4 *hi, Object *o)
{
    return func_081B70(lo, hi, o);
}

static __inline__ void ResolveLink(State *state)
{
    Link *link;

    if (state->link != 0) {
        link = (Link *)(D_0021F414 + state->link);
        if (link->valid == 0)
            state->link = 0;
        else
            state->link = (int)link;
    }
}

int func_156B20(Object *o)
{
    State *state;
    Node *node;
    Model *model;
    Vec4 lo;
    Vec4 hi;
    unsigned int flags;
    unsigned int all;
    unsigned int base;
    unsigned int plain;
    int far;

    state = o->state;
    node = o->node;
    ResolveLink(state);
    func_157D30((void *)state->link, o, 0);
    node->owner = o;
    node->kind = 2;
    node->prev = 0;
    node->next = 0;
    model = &o->cls->models[o->model];
    base = o->flags & 0x1420;
    plain = base | 1;
    flags = base | 0x81;
    if (model->solid == 0)
        flags = plain;
    if (model->second != 0)
        flags |= 0x100;
    if (model->third != 0)
        flags |= 0x200;
    if (o->cls->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    all = flags | 0x2000;
    if (state->separate == 0)
        all = flags | 0x2010;
    if (ProbeBounds(&lo, &hi, o) != 0) {
        far = IsFar(&lo, &hi);
        node->far = far;
        func_0951A0(&D_0024A578[far], node, &lo, &hi, all);
    }
    o->flags |= 0x10;
    return 1;
}
