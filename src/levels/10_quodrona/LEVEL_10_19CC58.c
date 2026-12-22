/* RAC5 role
 * Symbol: func_19CC58
 * Name: ActivateOttoGiant
 * Kind: descriptive
 * Subsystem: Moby classes / OttoGiant
 * Confidence: high
 * Behavior: Activation callback of the giant Otto. It resolves the offsets
 *   of its parameter block against the level base, dropping a link whose
 *   target has no model, saves the start transform twice in its state, and
 *   registers its collision box in the small or large pool depending on its
 *   extent. It then resets the timers, counters and flags of the fight, enters
 *   state 0 through func_19D5E8, installs func_19F5C0 as a callback and
 *   returns 1.
 * Evidence: The class table names this slot OttoGiant::activate. func_0823F0
 *   fills the two box corners and func_0958E0 inserts the box in one entry of
 *   D_00238AF8, as in the activation bodies of the same level. The purpose of
 *   most reset fields is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19CC58; one complete USA placement
 */

/* LEVEL_10.REL:0x19CC58 */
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
    unsigned int field5C;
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

static __inline__ int GetBounds(Vec4 *lo, Vec4 *hi, void *object)
{
    return func_0823F0(lo, hi, object);
}

static __inline__ void Register(Actor *object, Proxy *proxy)
{
    ModelEntry *entry;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int mask;
    unsigned int region;
    float dx;
    float dz;
    Vec4 lo;
    Vec4 hi;

    base = object->flags & 0x1420;
    entry = &object->model->entries[object->model_index];
    plain = base | 1;
    flags = base | 0x81;
    if (entry->shapes[0] == 0)
        flags = plain;
    if (entry->shapes[1] != 0)
        flags |= 0x100;
    if (entry->shapes[2] != 0)
        flags |= 0x200;
    if (object->model->group == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    mask = flags | 0x10;
    if (GetBounds(&lo, &hi, proxy->owner)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (8.0f < dx || 8.0f < dz)
            region = 1;
        else
            region = 0;
        proxy->region = region;
        func_0958E0(&D_00238AF8[region], proxy, &lo, &hi, mask);
    }
}

int func_19CC58(Actor *object)
{
    Params *params;
    State *state;
    Proxy *proxy;
    Actor *target;
    int i;

    params = object->params;
    func_02F7F0(params);
    func_02F850(params, object);
    params->mode = 3;
    if (params->link.offset != 0) {
        target = (Actor *)(D_0020F9F4 + params->link.offset);
        if (target->model == 0)
            params->link.object = 0;
        else
            params->link.object = target;
    }

    state = object->state;
    CopyTransform(state->initial, object->transform);
    proxy = &state->proxy;
    proxy->kind = 2;
    proxy->owner = object;
    proxy->prev = 0;
    proxy->next = 0;
    Register(object, proxy);

    state->effect = func_1A0EE8();
    state->field5C = 0xFFFFFFFF;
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
