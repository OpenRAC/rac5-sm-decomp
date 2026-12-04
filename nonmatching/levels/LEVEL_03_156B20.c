/* USA LEVEL_03.REL 0x156B20. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 404/392 bytes, 95 differing words.
 * First differing word +0x0.
 * Reopen when evidence supports this next step.
 * Confirm the descriptor dispatch and the effective 157D30 arity before revisiting the proxy flag construction.
 */
/* Initializes the proxy node and registers it when its two-point probe succeeds. */
typedef struct Actor Actor;
typedef struct Node Node;

typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[0xC];
    void *first;
    void *second;
    void *third;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct {
    char pad00[0x40];
    void *kind;
} Link;

typedef struct {
    union {
        unsigned int offset;
        Link *link;
    } lookup;
    unsigned char separate;
} State;

struct Node {
    Node *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Actor *owner;
    Node *previous;
};

struct Actor {
    char pad00[0x40];
    Class *class;
    unsigned char index;
    char pad45[0xF];
    State *state;
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern Pool D_0024A578[];
extern int func_081B70(void *start, void *end, void *actor);
extern void func_0951A0(Pool *pool, Node *node, Point *start, Point *end,
                       unsigned int flags);

static __inline__ unsigned int proxy_flags(Actor *actor)
{
    Class *class = actor->class;
    Model *model = &class->models[actor->index];
    unsigned int flags = (actor->flags & 0x1420) | 1;

    if (model->first != 0)
        flags |= 0x80;
    if (model->second != 0)
        flags |= 0x100;
    if (model->third != 0)
        flags |= 0x200;
    if (class->mode == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;
    flags |= 0x2000;
    if (actor->state->separate == 0)
        flags |= 0x10;
    return flags;
}

static __inline__ int pool_index(const Point *start, const Point *end)
{
    return end->x - start->x > 8.0f || end->z - start->z > 8.0f;
}

extern char *D_0021F414;
extern int func_157D30(void *owner, Actor *actor, int value);

int func_156B20(Actor *actor)
{
    State *state = actor->state;
    Node *node = actor->node;
    Point start, end;
    unsigned int flags;

    if (state->lookup.offset != 0) {
        Link *linked = (Link *)(D_0021F414 + state->lookup.offset);
        state->lookup.link = linked->kind != 0 ? linked : 0;
    }
    func_157D30(state->lookup.link, actor, 0);
    node->owner = actor;
    node->kind = 2;
    node->previous = 0;
    node->next = 0;

    flags = proxy_flags(actor);
    if (func_081B70(&start, &end, actor) != 0) {
        int far = pool_index(&start, &end);
        node->far = far;
        func_0951A0(&D_0024A578[far], node, &start, &end, flags);
    }
    actor->flags |= 0x10;
    return 1;
}
