/* USA LEVEL_10.REL [0x175CC8, 0x175F68).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 676/672 linked bytes, 157 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the source matrix and whether the two copies share the same constructor
 * lowering.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    char pad00[0xC];
    void *collision;
    void *shape;
    void *material;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char kind;
} Template;

typedef struct Object Object;

typedef struct {
    void *next;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    void *link;
} Proxy;

typedef struct {
    char pad00[0x50];
    Object *owner;
    void *controller;
    char pad58[0x28];
    float limit;
    int mode;
    float f88;
    float f8C;
    char pad90[0xB0];
    int count;
    float current[16];
    float previous[16];
    Proxy proxy;
    char pad1DC[0x44];
    int active;
} State;

struct Object {
    char pad00[0x40];
    Template *template;
    unsigned char model;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern char D_0023E540[];
extern char D_00238AF8[][0x68];
extern float D_00220D40[16];
extern int func_0823F0(void *low, void *high, void *obj);
extern void func_0958E0(void *pool, void *proxy, Point *low, Point *high, unsigned int flags);
extern void func_173898(int *object);
extern void func_175C50(void);

static __inline__ void copyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

int func_175CC8(Object *obj)
{
    State *state = obj->state;
    Proxy *proxy = &state->proxy;
    Model *model;
    Point low;
    Point high;
    unsigned int base;
    unsigned int flags;
    int far;

    state->owner = obj;
    obj->flags |= 0x20;
    state->controller = D_0023E540;
    state->count = 100;
    state->limit = 100.0f;
    state->mode = 0;
    state->f8C = 0.0f;
    state->f88 = 0.0f;
    copyTransform(state->current, D_00220D40);
    copyTransform(state->previous, D_00220D40);

    state->active = 0;
    proxy->owner = obj;
    proxy->kind = 2;
    proxy->link = 0;
    proxy->next = 0;
    base = obj->flags & 0x1420;
    model = &obj->template->models[obj->model];
    flags = model->collision ? base | 0x81 : base | 1;
    if (model->shape)
        flags |= 0x100;
    if (model->material)
        flags |= 0x200;
    if (obj->template->kind == 1)
        flags |= 0x800;
    if (obj->flags & 8)
        flags |= 0x400;
    if (func_0823F0(&low, &high, proxy->owner)) {
        far = 8.0f < high.x - low.x || 8.0f < high.z - low.z;
        proxy->far = far;
        func_0958E0(D_00238AF8[far], proxy, &low, &high, flags | 0x10);
    }
    func_173898((int *)&state->owner);
    func_175C50();
    return 1;
}
