/* USA LEVEL_09.REL [0x17DFC0, 0x17E174).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_09: 440/436 linked bytes, 94 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the proxy and bounds temporary lifetimes that keep the retail frame at 80
 * bytes.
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
extern unsigned int D_001F2474;
extern char D_00216E78[][0x68];
extern int func_07E810(void *low, void *high, void *obj);
extern void func_091CC8(void *pool, void *proxy, Point *low, Point *high, unsigned int flags);

int func_17DFC0(Fan *fan)
{
    unsigned int *links;
    FanState *state;
    FanProxy *proxy;
    ModelEntry *entry;
    Point low;
    Point high;
    unsigned int base;
    unsigned int flags;
    unsigned int style;
    int linked;
    int far;

    fan->drawMode = 0x28;
    links = fan->links;
    state = fan->state;
    linked = links[0] != 0;
    if (linked)
        links[0] = (unsigned int)(D_001F0894 + links[0]);
    proxy = &state->proxy;
    if (!linked)
        return 0;

    proxy->kind = 2;
    proxy->owner = fan;
    proxy->link = 0;
    proxy->next = 0;
    base = fan->flags & 0x1420;
    entry = &fan->template->models[fan->model];
    flags = entry->collision ? base | 0x81 : base | 1;
    if (entry->shape)
        flags |= 0x100;
    if (entry->material)
        flags |= 0x200;
    if (fan->template->kind == 1)
        flags |= 0x800;
    if (fan->flags & 8)
        flags |= 0x400;
    style = flags | D_001F2474;
    if (func_07E810(&low, &high, proxy->owner)) {
        far = (8.0f < high.x - low.x || 8.0f < high.z - low.z);
        proxy->far = far;
        func_091CC8(D_00216E78[far], proxy, &low, &high, style);
    }
    fan->timer = 0.10000000894069672f;
    D_001F2474 |= 8;
    state->frame = 0;
    return 1;
}
