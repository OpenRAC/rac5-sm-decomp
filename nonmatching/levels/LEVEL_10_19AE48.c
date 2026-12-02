/* USA LEVEL_10.REL at 0x19AE48. pinned linked 792/800 bytes.
 * 170 differing words. First difference +0x0C.
 * Compare the early rebase failures and the flag selection against other accepted object initializers.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char data[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    void *shapes[3];
    char pad18[0x1C];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;
typedef struct Proxy Proxy;
struct Proxy {
    Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char region;
    void *owner;
    Proxy *prev;
};

extern Region D_00238AF8[];
extern int func_0823F0(Vec4 *lo, Vec4 *hi, void *object);
extern void func_0958E0(Region *region, Proxy *proxy, Vec4 *lo, Vec4 *hi,
                       unsigned int mask);

static __inline__ void CopyTransform(float *dst, const float *src)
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

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int mask = (flags & 0x1420) | 1;

    if (entry->shapes[0] != 0)
        mask |= 0x80;
    if (entry->shapes[1] != 0)
        mask |= 0x100;
    if (entry->shapes[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if (flags & 8)
        mask |= 0x400;
    return mask;
}

static __inline__ void InitProxy(Proxy *proxy, void *owner)
{
    proxy->kind = 2;
    proxy->owner = owner;
    proxy->prev = 0;
    proxy->next = 0;
}
typedef struct Actor Actor;
typedef union { unsigned int offset; Actor *object; } ObjRef;
typedef struct { ObjRef refs[4]; } Params;
typedef struct {
    char pad00[0x40];
    float initial[16];
    char pad80[0x18];
    unsigned char started;
    char pad99[0xF];
    Proxy proxy;
    char padC0[4];
    int fieldC4;
    int effect;
    int fieldCC;
    char padD0[0x1C];
    Vec3 position;
    char padF8[4];
    int fieldFC;
    float forward_x;
    float forward_z;
    int field108;
    int field10C;
} State;

typedef struct {
    char pad00[0xDC];
    void (*update)(char *);
} CallbackData;

struct Actor {
    float transform[16];
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[2];
    CallbackData *callbacks;
    char pad4C[8];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int state_flags;
};

extern int D_00238C90;
extern char *D_0020F9F4;
extern int func_1BD8E0(void);
extern void func_19B4E0(Actor *object, int mode);
extern void func_19CB18(char *object);

static __inline__ int Rebase(ObjRef *ref)
{
    unsigned int offset = ref->offset;
    if (offset == 0)
        return 0;
    ref->object = (Actor *)(D_0020F9F4 + offset);
    return 1;
}

static __inline__ int RebaseWithModel(ObjRef *ref)
{
    Actor *target;
    unsigned int offset = ref->offset;
    if (offset == 0)
        return 0;
    target = (Actor *)(D_0020F9F4 + offset);
    ref->object = target->model != 0 ? target : 0;
    return target->model != 0;
}

int func_19AE48(Actor *object)
{
    Params *params;
    State *state;
    Vec4 lo, hi;
    unsigned int mask;

    if (D_00238C90 >= 4)
        return 0;
    params = object->params;
    if (!Rebase(&params->refs[0]) || !Rebase(&params->refs[1]) ||
        !Rebase(&params->refs[2]) || !RebaseWithModel(&params->refs[3]))
        return 0;

    state = object->state;
    state->started = 0;
    InitProxy(&state->proxy, object);
    mask = ProxyFlags(object->model, object->model_index, object->flags) | 0x10;
    if (func_0823F0(&lo, &hi, state->proxy.owner)) {
        unsigned int region = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->proxy.region = region;
        func_0958E0(&D_00238AF8[region], &state->proxy, &lo, &hi, mask);
    }

    state->fieldC4 = 0;
    state->fieldCC = 0;
    state->effect = func_1BD8E0();
    state->fieldFC = 0;
    state->forward_x = object->transform[8];
    state->forward_z = object->transform[10];
    state->field108 = 0;
    state->field10C = 0;
    state->position.x = object->transform[12];
    state->position.y = object->transform[13];
    state->position.z = object->transform[14];
    object->mode = 0;
    CopyTransform(state->initial, object->transform);
    func_19B4E0(object, 1);
    object->callbacks->update = func_19CB18;
    object->flags |= 0x800000;
    return 1;
}
