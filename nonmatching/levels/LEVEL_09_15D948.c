/* USA LEVEL_09.REL [0x15D948, 0x15DBC8).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_09: 628/640 linked bytes, 132 differing words,
 * first differing word +0x5C.
 *
 * Retry: Recover the nested registration branch and conditional move forms. The memset import
 * already passes at its retail site.
 */

typedef struct Object Object;
typedef struct Config Config;

typedef struct {
    char pad00[0xC];
    void *volume[3];
    char pad18[0x10];
    float factor;
    char pad2C[8];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char collisionClass;
} Type;

typedef struct {
    unsigned short handle;
    unsigned char type;
    unsigned char layer;
    Object *source;
    float low[3];
    float high[3];
    unsigned char registeredLayer;
    char pad21;
    unsigned short flags;
    char pad24[8];
    float setting;
    char pad30[8];
    unsigned char marker;
    char pad39[3];
} State;

struct Object {
    char pad00[0x30];
    float position[3];
    char pad3C[4];
    Type *type;
    unsigned char model;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int collisionFlags;
    char pad68[0xF];
    unsigned char behavior;
    unsigned int flags;
};

struct Config {
    char pad00[0x29];
    unsigned char mode;
    char pad2A[6];
    Object *owner;
    Object *link;
    char pad38[5];
    unsigned char option;
};

typedef struct {
    char data[0x68];
} Layer;

typedef struct {
    int key;
    float setting;
    char pad08[8];
} Preset;

extern Layer D_00216E78[];
extern Preset D_00203A00[][4];
extern int D_002043F0;
extern void *memset(void *dst, int byte, unsigned int size);
extern int func_02E790(unsigned char *config, void *object);
extern void func_163230(char *object, char *member, int callback);
extern void func_15F7C8(char *object);
extern void func_15EEB8(char *object);
extern void func_0133E8(State *state, Object *object, int mode, int flags);
extern void func_0919C8(Layer *layer, State *state, float *low, float *high, unsigned int flags);
extern int func_027298(void);

int func_15D948(Object *obj)
{
    Config *config = obj->config;
    State *state = obj->state;
    Object *source;
    Model *model;
    float low[3], high[3];
    unsigned int sourceFlags, flags;

    obj->flags = (obj->flags & 0xFFF0FFFFu) | 0x20000;
    memset(state, 0, sizeof(*state));
    if (obj->mode >= 3 || !func_02E790((unsigned char *)config, obj) || config->link == 0)
        return 0;

    if (obj->mode == 13) {
        if (config->owner != 0)
            func_163230((char *)config->owner, (char *)obj, (int)func_15F7C8);
    } else if (config->owner != 0) {
        func_163230((char *)config->owner, (char *)obj, (int)func_15EEB8);
    }
    func_0133E8(state, obj, 1, 0x1010);
    source = state->source;
    low[0] = state->low[0] + source->position[0];
    low[1] = state->low[1] + source->position[1];
    low[2] = state->low[2] + source->position[2];
    high[0] = state->high[0] + source->position[0];
    high[1] = state->high[1] + source->position[1];
    high[2] = state->high[2] + source->position[2];

    sourceFlags = source->collisionFlags;
    model = &source->type->models[source->model];
    flags = (sourceFlags & 0x1420u) | 1;
    if (model->volume[0] != 0)
        flags |= 0x80;
    if (model->volume[1] != 0)
        flags |= 0x100;
    if (model->volume[2] != 0)
        flags |= 0x200;
    state->layer = state->registeredLayer;
    if (source->type->collisionClass == 1)
        flags |= 0x800;
    if (sourceFlags & 8)
        flags |= 0x400;
    func_0919C8(&D_00216E78[state->registeredLayer], state, low, high, flags | state->flags);

    {
        int variant = func_027298();
        state->setting = D_00203A00[D_002043F0 - 1][variant].setting;
    }
    obj->type->models[obj->model].factor = 1.0f;
    if (config->option != 0)
        config->mode = 3;
    state->marker = 0xFF;
    obj->behavior = 0x4B;
    return 1;
}
