/* USA LEVEL_10.REL [0x169250, 0x169424).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 472/468 linked bytes, 109 differing words,
 * first differing word +0x0.
 *
 * Retry: Confirm the proxy setup argument lifetimes around the registration call.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    char pad00[0x0C];
    void *collision;
    void *shape;
    void *material;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *models;
    char pad08[0x37];
    unsigned char kind;
} Template;

typedef struct Spawner Spawner;
typedef struct Obj169818 Obj169818;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char far;
    Spawner *owner;
    int previous;
    Point position;
    char pad18[4];
    float f1C;
    float f20;
} SpawnState;

struct Spawner {
    char pad00[0x30];
    Point position;
    char pad3C[4];
    Template *template;
    unsigned char model;
    char pad45[0x0F];
    unsigned int *links;
    SpawnState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x0F];
    unsigned char updateMode;
};

extern unsigned char *D_0020F9F4;
extern char D_00238AF8[][0x68];
extern int func_0823F0(void *low, void *high, void *obj);
extern void func_0955E0(void *pool, void *state, Point *low, Point *high, unsigned int flags);
extern void func_169818(Obj169818 *obj, unsigned char state);

int func_169250(Spawner *obj)
{
    unsigned int *links;
    unsigned char *linked;
    SpawnState *state;
    ModelEntry *entry;
    Point low;
    Point high;
    unsigned int base;
    unsigned int flags;
    unsigned int style;
    int far;

    links = obj->links;
    if (links[0] != 0) {
        linked = D_0020F9F4 + links[0];
        if (*(void **)(linked + 0x40) != 0)
            links[0] = (unsigned int)linked;
        else
            links[0] = 0;
        if (links[0] != 0) {
            *(unsigned int *)(links[0] + 0x64) |= 0x10;
            *(unsigned int *)(links[0] + 0x64) |= 0x20;
        }
    }

    state = obj->state;
    state->kind = 2;
    state->id = 0xFFFF;
    state->owner = obj;
    base = obj->flags & 0x1420;
    entry = &obj->template->models[obj->model];
    flags = entry->collision ? base | 0x81 : base | 1;
    if (entry->shape)
        flags |= 0x100;
    if (entry->material)
        flags |= 0x200;
    if (obj->template->kind == 1)
        flags |= 0x800;
    if (obj->flags & 8)
        flags |= 0x400;
    style = flags | 0x10;
    if (func_0823F0(&low, &high, obj)) {
        far = (8.0f < high.x - low.x || 8.0f < high.z - low.z);
        state->far = far;
        func_0955E0(D_00238AF8[far], state, &low, &high, style);
    }

    state->previous = 0;
    state->position.x = obj->position.x;
    state->position.y = obj->position.y;
    state->position.z = obj->position.z;
    state->f20 = 0.09333333373f;
    state->f1C = 0.09333333373f;
    func_169818((Obj169818 *)obj, 0);
    obj->updateMode = 0x20;
    return 1;
}
