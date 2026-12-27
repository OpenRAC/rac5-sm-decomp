/* RAC5 role
 * Symbol: func_169250
 * Name: ActivateEliteSpawner
 * Kind: descriptive
 * Subsystem: Actors / Spawners
 * Confidence: high
 * Behavior: Activation callback of an elite enemy spawner. It turns the
 *   linked object's stored offset into a pointer, or clears it when that
 *   object is empty, and sets two flag bits on the linked object. It then
 *   prepares the collision record, registers the bounding box in the small or
 *   large list, copies the position into the state, enters state 0 through
 *   func_169818 and returns 1.
 * Evidence: The body is the activate slot of EliteSpawner. The offset is
 *   added to the base pointer D_0020F9F4, func_0823F0 fills the box corners
 *   and func_0955E0 registers the record in the table D_00238AF8. The meaning
 *   of flags 0x10 and 0x20 and of the two 0.0933 values is still unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x16A588
 */

/* LEVEL_10.REL:0x16A588 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

static __inline__ void CopyPoint(Point *dst, Point *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int func_169250(Spawner *obj)
{
    unsigned int *links;
    unsigned char *linked;
    SpawnState *state;
    ModelEntry *entry;
    Point low;
    Point high;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int style;
    int far;
    float dx;
    float dz;

    links = obj->links;
    if (links[0] != 0) {
        linked = D_0020F9F4 + links[0];
        if (*(void **)(linked + 0x40) == 0)
            links[0] = 0;
        else
            links[0] = (unsigned int)linked;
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
    plain = base | 1;
    flags = base | 0x81;
    if (entry->collision == 0)
        flags = plain;
    if (entry->shape)
        flags |= 0x100;
    if (entry->material)
        flags |= 0x200;
    if (obj->template->kind == 1)
        flags |= 0x800;
    if ((obj->flags >> 3) & 1)
        flags |= 0x400;
    style = flags | 0x10;
    if (func_0823F0(&low, &high, obj)) {
        dx = high.x - low.x;
        dz = high.z - low.z;
        if (8.0f < dx || 8.0f < dz)
            far = 1;
        else
            far = 0;
        state->far = far;
        func_0955E0(D_00238AF8[far], state, &low, &high, style);
    }

    state->previous = 0;
    CopyPoint(&state->position, &obj->position);
    state->f1C = (0.093333334f * STEP);
    state->f20 = (0.093333334f * STEP);
    func_169818((Obj169818 *)obj, 0);
    obj->updateMode = 0x20;
    return 1;
}
