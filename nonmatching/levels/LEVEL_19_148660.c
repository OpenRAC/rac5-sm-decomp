/* Applies the new state and rebuilds collision flags for the pooled handle.
 * USA LEVEL_19.REL at 0x148660. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_19.REL at 0x148660, 292/300 bytes, 57 differing words, first at
 * +0x38.
 * The entry reads the object argument and materializes a new second argument
 * before the first call. Reopen after reviewing the caller declaration and
 * recovering the live ranges in the conditional flag computation.
 */
typedef struct Actor Actor;

typedef struct {
    char pad0[0xC];
    void *fieldC;
    void *field10;
    void *field14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad0[4];
    ModelEntry *entries;
    char pad8[0x37];
    unsigned char mode;
} Model;

typedef struct {
    unsigned short node;
    unsigned char pad2;
    unsigned char pool;
} Handle;

typedef struct {
    Actor *child;
    char pad4[0x18];
    Handle handle;
} State;

struct Actor {
    char pad0[0x40];
    Model *model;
    unsigned char modelIndex;
    unsigned char stateCode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad0[8];
    unsigned short flags;
    char padA[6];
} PoolNode;

typedef struct {
    char pad0[0x64];
    PoolNode *nodes;
} Pool;

extern const unsigned char D_002E5188[];
extern const unsigned char D_001C5160[];
extern Pool D_001DE578[];
extern void func_062428(Actor *actor, const void *effect, const void *config);
extern void func_166420(Actor *actor, unsigned char mode);

void func_148660(Actor *actor)
{
    State *state = actor->state;
    ModelEntry *entry;
    unsigned int flags;

    func_062428(actor, D_002E5188, D_001C5160);
    func_166420(actor, 0);

    actor->stateCode = 2;
    actor->flags |= 0x20;
    actor->timer = 0.0f;

    entry = &actor->model->entries[actor->modelIndex];
    flags = (actor->flags & 0x1420) | 1;
    if (entry->fieldC)
        flags |= 0x80;
    if (entry->field10)
        flags |= 0x100;
    if (entry->field14)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;

    if (state->handle.node != 0xFFFF)
        D_001DE578[state->handle.pool].nodes[state->handle.node].flags = flags | 0x1018;
    if (state->child) {
        state->child->flags |= 0x10;
        state->child->flags |= 0x20;
    }
}
