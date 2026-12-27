/* RAC5 role
 * Symbol: func_17DFC0
 * Name: ActivateLevel09CpuFan
 * Kind: descriptive
 * Subsystem: Actors / Moving props
 * Confidence: high
 * Behavior: Activation callback of a processor fan prop. It returns 0 when
 *   the creation data holds no linked object; otherwise it turns the stored
 *   offset into a pointer, prepares the collision proxy, builds the category
 *   mask from the object, its type record and a global flag word, and
 *   registers the bounding box in the small or large list. It then sets the
 *   fan's step value and frame, sets flag 8 in the global word and returns 1.
 * Evidence: The body is the activate slot of Lvl09CPUFan. The offset is
 *   added to the base pointer D_001F0894, func_07E810 fills the box corners
 *   and func_091CC8 registers the proxy in the table D_00216E78. The meaning
 *   of the global flag word is still unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x17F418
 */

/* LEVEL_09.REL:0x17F418 */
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

typedef struct Fan Fan;

typedef struct {
    int next;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char far;
    Fan *owner;
    int link;
} FanProxy;

typedef struct {
    int frame;
    FanProxy proxy;
} FanState;

struct Fan {
    char pad00[0x40];
    Template *template;
    unsigned char model;
    char pad45[0x0F];
    unsigned int *links;
    FanState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
    char pad74[2];
    unsigned char drawMode;
};

extern unsigned char *D_001F0894;
typedef struct { unsigned int flags; } PendingFlags;
extern PendingFlags D_001F2474;
extern char D_00216E78[][0x68];
extern int func_07E810(void *low, void *high, void *obj);
extern void func_091CC8(void *pool, void *proxy, Point *low, Point *high, unsigned int flags);

static __inline__ int ResolveLink(unsigned int *link)
{
    if (*link == 0)
        return 0;
    *link = (unsigned int)(D_001F0894 + *link);
    return 1;
}

static __inline__ void RegisterProxy(FanProxy *proxy, unsigned int style)
{
    Point low;
    Point high;
    float dx;
    float dz;
    int far;

    if (func_07E810(&low, &high, proxy->owner)) {
        dx = high.x - low.x;
        dz = high.z - low.z;
        if (8.0f < dx || 8.0f < dz)
            far = 1;
        else
            far = 0;
        proxy->far = far;
        func_091CC8(D_00216E78[far], proxy, &low, &high, style);
    }
}

int func_17DFC0(Fan *fan)
{
    FanState *state;
    FanProxy *proxy;
    ModelEntry *entry;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int style;

    fan->drawMode = 0x28;
    state = fan->state;
    if (!ResolveLink(fan->links))
        return 0;

    proxy = &state->proxy;
    proxy->kind = 2;
    proxy->owner = fan;
    proxy->link = 0;
    proxy->next = 0;
    base = fan->flags & 0x1420;
    entry = &fan->template->models[fan->model];
    plain = base | 1;
    flags = base | 0x81;
    if (entry->collision == 0)
        flags = plain;
    if (entry->shape)
        flags |= 0x100;
    if (entry->material)
        flags |= 0x200;
    if (fan->template->kind == 1)
        flags |= 0x800;
    if ((fan->flags >> 3) & 1)
        flags |= 0x400;
    style = flags | D_001F2474.flags;
    RegisterProxy(proxy, style);
    fan->timer = (0.025000002f * STEP);
    D_001F2474.flags |= 8;
    state->frame = 0;
    return 1;
}
