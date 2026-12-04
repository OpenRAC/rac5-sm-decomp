/* USA LEVEL_04.REL body at 0x1C30D8. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 692 of 688 bytes, 164 differing words.
 * First differing word at +0x0 in the representative placement.
 * Recover the original vector temporaries and memset call placement.
 */
typedef struct Actor Actor;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 u, v, w, position;
} Transform;

typedef struct {
    char unknown_00[0x24];
    unsigned int kind;
    char unknown_28[0x1C];
} SpawnEntry;

typedef struct {
    char unknown_00[0x34];
    SpawnEntry *entries;
    unsigned int entryCount;
} SpawnTable;

typedef struct {
    char unknown_00[0x28];
    float f28;
    char unknown_2c[8];
} ActorClass;

typedef struct {
    char unknown_00[4];
    ActorClass *classes;
} ActorTable;

typedef struct {
    char unknown_00[0xDC];
    void (*update)(Actor *);
} ActorCallbacks;

typedef struct {
    void *next;
    char unknown_04[0xA];
    unsigned char mode;
    char unknown_0f;
    Actor *self;
    void *back;
    void *w18;
    void *w1c;
    Actor *owner;
    char unknown_24[0x10];
    float f34;
    char unknown_38[0xC];
    float f44;
    char unknown_48[0xC];
    float f54;
    void *w58;
    char unknown_5c[0x60];
    unsigned char bbc, bbd, bbe, bbf;
    unsigned char bc0, bc1, bc2, bc3;
    unsigned int wc4;
} State;

struct Actor {
    Transform matrix;
    ActorTable *table;
    unsigned char classIndex;
    char unknown_45[3];
    ActorCallbacks *callbacks;
    char unknown_4c[0xC];
    State *state;
    char unknown_5c[8];
    unsigned int flags;
    char unknown_68[8];
    float timer;
};

extern SpawnTable *D_002201B0;
extern const Vec4 D_00231808;
extern unsigned int D_002225D8;
extern unsigned int D_002B25DC;
extern void *memset(void *dst, int value, unsigned int size);
extern Actor *func_07F9D0(SpawnEntry *entry, unsigned int kind, const void *transform, int limit);
extern void func_1C56F8(Actor *, float *);
extern void func_1C5470(Actor *);
extern void func_1C5238(Actor *, int);
extern void func_1C5EF0(Actor *);

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

Actor *func_1C30D8(Actor *owner, const Vec4 *position, const Vec4 *direction)
{
    Transform matrix;
    SpawnTable *table;
    SpawnEntry *entry = 0;
    unsigned int i;
    Actor *actor;
    State *state;
    float step = 0.0f;

    Cross(&matrix.u, &D_00231808, direction);
    Cross(&matrix.v, direction, &matrix.u);
    matrix.w.x = direction->x;
    matrix.w.y = direction->y;
    matrix.w.z = direction->z;
    matrix.w.w = 0.0f;
    matrix.position.x = position->x;
    matrix.position.y = position->y;
    matrix.position.z = position->z;
    matrix.position.w = position->w;

    table = D_002201B0;
    for (i = 0; i < table->entryCount; ++i) {
        if (table->entries[i].kind == 0xCDE706C1) {
            entry = &table->entries[i];
            break;
        }
    }
    actor = entry ? func_07F9D0(entry, 0x66B80B74, &matrix, 0xFF) : 0;
    if (actor == 0)
        return 0;

    state = actor->state;
    memset(state, 0, sizeof(*state));
    state->owner = owner;
    state->bbc = 0;
    state->bbd = 0;
    state->bbf = 0;
    state->bbe = 0;
    state->f44 = 0.0f;
    state->f34 = 0.0f;
    state->f54 = 0.0f;
    state->w1c = 0;
    state->w18 = 0;
    state->w58 = 0;
    state->bc1 = 0;
    state->bc2 = 0;
    state->bc3 = 0;
    state->wc4 = 0;
    actor->flags |= 0x20000;
    actor->table->classes[actor->classIndex].f28 = 0.3f;
    state->mode = 2;
    state->next = 0;
    state->self = actor;
    state->back = 0;
    func_1C56F8(actor, &step);
    actor->matrix.position.y -= step - 0.2f;
    func_1C5470(actor);
    func_1C5238(actor, 1);
    actor->timer = 0.0f;
    actor->callbacks->update = func_1C5EF0;
    actor->flags |= 0x20;
    D_002225D8 = (D_002225D8 & 0xF800FFFF) | (D_002B25DC << 16);
    return actor;
}
