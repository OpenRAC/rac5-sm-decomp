/* USA LEVEL_10.REL at 0x18C298. gnu-ee-trial-divpad linked 920/952 bytes.
 * 237 differing words. First difference +0x00.
 * Recover the stack ownership of the temporary effect record and compare the packed collision-mask idiom.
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

typedef struct {
    char pad00[0x14];
    float volume, pitch, inner, outer;
} Sound;
typedef struct {
    Proxy proxy;
    float angle;
    float velocity;
} State;
typedef struct {
    Vec3 xyz;
    float w;
} Basis;
typedef struct {
    Basis right, up, forward, position;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
} Object;
typedef struct {
    Vec4 up, right;
    Vec3 forward, position;
    float extent, range;
    const void *defaults;
} EffectParams;

extern unsigned int D_00211474;
extern Sound *D_00211478;
extern char D_003A0028[];
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_081000(Object *object, Sound *sound, void *handle, int loop,
                        int mode, int spatial, unsigned char priority, int play,
                        float volume, float pitch, float inner, float outer);
extern void func_127168(Vec3 *up, Vec3 *forward, const Vec3 *src_up,
                        const Vec3 *src_forward, float sine, float cosine);
extern void func_102898(unsigned int effect, EffectParams *params, int count,
                        float x, float y);

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

void func_18C298(Object *object)
{
    State *state;
    float overflow, step, cosine, sine;
    int stopped = 0;
    unsigned int mask;
    union {
        EffectParams effect;
        struct { Vec4 lo, hi; } bounds;
    } local;

    if (object->mode != 1)
        return;

    state = object->state;
    state->velocity += 0.006981317885220051f;
    state->angle += state->velocity;
    overflow = state->angle - 1.5707963705062866f;
    if (overflow >= 0.0f) {
        Sound *sound = D_00211478;
        if (sound != 0)
            func_081000(object, sound, 0, 0, 0, 0, 0, 1,
                        sound->volume, sound->pitch, sound->inner, sound->outer);
        object->mode = 2;
        stopped = 1;
        state->velocity -= overflow;
    }

    step = state->velocity;
    cosine = cosf(step);
    sine = sqrtf(1.0f - cosine * cosine);
    if (step < 0.0f)
        sine = -sine;
    func_127168(&object->up.xyz, &object->forward.xyz, &object->up.xyz,
                &object->forward.xyz, sine, cosine);

    if (stopped) {
        EffectParams *effect = &local.effect;
        effect->up.x = object->up.xyz.x;
        effect->up.y = object->up.xyz.y;
        effect->up.z = object->up.xyz.z;
        effect->up.w = 1.0f;
        effect->right.x = object->right.xyz.x;
        effect->right.y = object->right.xyz.y;
        effect->right.z = object->right.xyz.z;
        effect->right.w = 1.0f;
        effect->forward.x = -object->forward.xyz.x;
        effect->forward.y = -object->forward.xyz.y;
        effect->forward.z = -object->forward.xyz.z;
        effect->position.x = object->position.xyz.x + object->up.xyz.x;
        effect->position.y = (object->position.xyz.y + object->up.xyz.y) + 0.2f;
        effect->position.z = object->position.xyz.z + object->up.xyz.z;
        effect->extent = 0.1745329350233078f;
        effect->range = 0.3490658700466156f;
        effect->defaults = D_003A0028;
        func_102898(D_00211474, effect, 100, 0.0f, 0.0f);
    }

    mask = ProxyFlags(object->model, object->model_index, object->flags);
    if (func_0823F0(&local.bounds.lo, &local.bounds.hi, state->proxy.owner)) {
        unsigned int region = local.bounds.hi.x - local.bounds.lo.x > 8.0f ||
                              local.bounds.hi.z - local.bounds.lo.z > 8.0f;
        Unlink(&state->proxy);
        state->proxy.region = region;
        func_0958E0(&D_00238AF8[region], &state->proxy, &local.bounds.lo,
                    &local.bounds.hi, mask);
    } else {
        Unlink(&state->proxy);
    }
}
