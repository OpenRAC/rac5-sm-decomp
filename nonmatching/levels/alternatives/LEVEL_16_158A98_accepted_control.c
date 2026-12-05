/* USA LEVEL_16.REL at 0x158A98. Retained nonmatching body.
 * pinned, gnu-ee-trial assembler with -fno-gcse. SN links 436 bytes
 * versus 432 retail bytes, with 77 differing words (previously 107).
 * The first difference is +0x4C.
 * Reopen: Match the lifetime of the registration flags across the bounds call and the first registration stores.
 */

typedef struct Obj Obj;

typedef struct {
    char prefix[0xc];
    unsigned int at0c, at10, at14;
    char padding18[0x10];
    float rate;
    char padding2c[8];
} ModelEntry;

typedef struct {
    char prefix[4];
    ModelEntry *entries;
    char padding08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    float scaleX, scaleZ;
    unsigned char mode, type, option;
} Config;

typedef struct {
    unsigned short handle;
    unsigned char type, pool;
    Obj *owner;
    unsigned int at08, at0c, at10;
} State;

struct Obj {
    char prefix[0x40];
    Model *model;
    unsigned char modelIndex, state;
    char padding46[0xe];
    Config *config;
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[0xf];
    unsigned char at77;
};

extern Pool D_001DE3F8[];
extern unsigned int func_112E00(void);
extern int func_112A88(int mode, int type, int option);
extern int func_0748A0(void *low, void *high, void *obj);
extern void func_085E58(Pool *pool, State *state, float *low, float *high,
                         unsigned int flags);


typedef struct {
    float x, y, z, w;
} Vec4;

static __inline__ int far_pool(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;
    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

int func_158A98(Obj *obj)
{
    State *state = obj->data;
    Config *config = obj->config;
    ModelEntry *model;
    unsigned int base, alternate, bits;
    Vec4 low, high;
    int pool;

    state->at08 = 0;
    state->at0c = 0;
    state->at10 = 0;
    if (func_112E00())
        obj->state = 1;
    if (func_112A88(config->mode, config->type, config->option))
        return -1;

    config->scaleX *= 0.03333333507180214f;
    config->scaleZ *= 0.03333333507180214f;

    if (obj->state != 0) {
        state->type = 2;
        state->handle = 0xffff;
        state->owner = obj;
        model = &obj->model->entries[obj->modelIndex];
        base = obj->flags & 0x1420;
        alternate = base | 0x81;
        bits = base | 1;
        if (model->at0c != 0)
            bits = alternate;
        if (model->at10 != 0)
            bits |= 0x100;
        if (model->at14 != 0)
            bits |= 0x200;
        if (obj->model->kind == 1)
            bits |= 0x800;
        if ((obj->flags >> 3) & 1)
            bits |= 0x400;
        if (func_0748A0(&low, &high, obj)) {
            pool = far_pool(&low, &high);
            state->pool = pool;
            func_085E58(&D_001DE3F8[pool], state, &low.x, &high.x, bits);
        }
    } else {
        obj->flags |= 0x20U;
    }
    obj->at77 = 0x40;
    return 1;
}
