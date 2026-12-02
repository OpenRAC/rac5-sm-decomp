/* USA LEVEL_10.REL at 0x19CC58. pinned linked 884/884 bytes.
 * 175 differing words. First difference +0x04.
 * Test the descending clear loop and both matrix copies against the accepted Otto update layout.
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
typedef struct {
    unsigned char control[0x29];
    unsigned char mode;
    char pad2A[2];
    union { unsigned int offset; Actor *object; } link;
} Params;
typedef struct {
    float initial[16];
    Proxy proxy;
    int effect;
    int field5C;
    float timeout;
    int field64;
    int field68;
    float initial_y;
    int field70;
    int field74;
    unsigned char active;
    char pad79[3];
    int field7C;
    int field80;
    int field84;
    int field88;
    float field8C;
    float field90;
    int field94;
    int field98;
    int field9C;
    int fieldA0;
    int fieldA4;
    float reference[16];
    int counters[8];
    char pad108[8];
    int field110;
    int field114;
    int field118;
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

extern char *D_0020F9F4;
extern void func_02F7F0(Params *params);
extern int func_02F850(Params *params, Actor *object);
extern int func_1A0EE8(void);
extern void func_19D5E8(Actor *object, int mode);
extern void func_19F5C0(char *object);

int func_19CC58(Actor *object)
{
    Params *params = object->params;
    State *state;
    Vec4 lo, hi;
    unsigned int mask;
    int i;

    func_02F7F0(params);
    func_02F850(params, object);
    params->mode = 3;
    if (params->link.offset != 0) {
        Actor *target = (Actor *)(D_0020F9F4 + params->link.offset);
        params->link.object = target->model != 0 ? target : 0;
    }

    state = object->state;
    CopyTransform(state->initial, object->transform);
    InitProxy(&state->proxy, object);
    mask = ProxyFlags(object->model, object->model_index, object->flags) | 0x10;
    if (func_0823F0(&lo, &hi, state->proxy.owner)) {
        unsigned int region = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->proxy.region = region;
        func_0958E0(&D_00238AF8[region], &state->proxy, &lo, &hi, mask);
    }

    state->effect = func_1A0EE8();
    state->field5C = -1;
    state->timeout = 150.0f;
    state->field64 = 0;
    state->field68 = 0;
    state->initial_y = object->transform[13];
    state->active = 1;
    state->field8C = 60.0f;
    state->field90 = 10.0f;
    state->field70 = 0;
    state->field74 = 0;
    state->field7C = 0;
    state->field80 = 0;
    state->field84 = 0;
    state->field94 = 0;
    state->field98 = 0;
    state->field9C = 0;
    state->fieldA0 = 0;
    state->fieldA4 = 0;
    state->field110 = 0;
    state->field114 = 0;
    state->field118 = 0;
    state->field88 = 0;
    CopyTransform(state->reference, object->transform);
    for (i = 7; i >= 0; --i)
        state->counters[i] = 0;

    object->state_flags = (object->state_flags & 0xFFF0FFFFu) | 0x20000;
    func_19D5E8(object, 0);
    object->callbacks->update = func_19F5C0;
    state->field118 = 0;
    return 1;
}
