/* Changes the object's state and refreshes or releases the associated
   render proxy. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int flag0C, flag10, flag14;
    char pad18[0x1C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
    char pad08[0x37];
    unsigned char mode;
} Config;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char bank;
    void *owner;
} Proxy;

typedef struct {
    char pad00[8];
    Proxy proxy;
    char pad10[4];
    void *particles[2];
    void *secondary_particles[2];
    void *effect;
    float countdown;
    char pad2C[8];
    unsigned char flag34, flag35, effect_id, flag37;
} State;

typedef struct {
    char pad00[8];
    float scale;
} Visual;

typedef struct {
    char pad00[4];
    int id;
} Parameters;

typedef struct {
    char pad00[0x40];
    Config *config;
    unsigned char index, mode, triggered;
    char pad47;
    Visual *visual;
    char pad4C[8];
    Parameters *parameters;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float motion;
} Object;

typedef struct {
    char data[0x68];
} ProxyPool;

extern ProxyPool D_001DE3F8[];
extern void *D_001A43C8;
extern void func_073680(void *);
extern void func_086440(ProxyPool *, unsigned int);
extern void func_06FBD0(Object *, float, unsigned int);
extern void func_06FCA8(Object *, int, int, int, float, float);
extern unsigned char func_14AF78(int, Object *, void *, void *, void *, float, float);
extern int func_0748A0(Vec4 *, Vec4 *, void *);
extern void func_085E58(ProxyPool *, Proxy *, Vec4 *, Vec4 *, unsigned int);
extern void func_0883B0(void *);

static __inline__ unsigned int proxy_flags(Object *object, unsigned int flags,
                                         unsigned int mask)
{
    Entry *entry = &object->config->entries[object->index];
    unsigned int result = (flags & mask) | 1;

    if (entry->flag0C != 0)
        result |= 0x80;
    if (entry->flag10 != 0)
        result |= 0x100;
    if (entry->flag14 != 0)
        result |= 0x200;
    if (object->config->mode == 1)
        result |= 0x800;
    if (object->flags & 8)
        result |= 0x400;
    return result | 0x10;
}

static __inline__ void remove_proxy(Proxy *proxy)
{
    if (proxy->index != 0xFFFFu)
        func_086440(&D_001DE3F8[proxy->bank], proxy->index);
    proxy->index = 0xFFFFu;
}

static __inline__ void clear_particle(void **slot)
{
    if (*slot) {
        if (*slot == D_001A43C8)
            D_001A43C8 = 0;
        else
            func_0883B0(*slot);
        *slot = 0;
    }
}

void func_1715E0(Object *object, int requested_mode)
{
    State *state = object->state;
    Parameters *parameters = object->parameters;
    unsigned char mode = requested_mode;
    Proxy *proxy;
    unsigned int flags;
    unsigned int bank, i;
    Vec4 first, second;

    if (object->mode == mode)
        return;

    if (state->effect) {
        func_073680(state->effect);
        state->effect = 0;
    }
    object->visual->scale = 1.0f;
    object->flags &= ~0x820u;

    switch (mode) {
    case 0:
        remove_proxy(&state->proxy);
        object->flags |= 0x400;
        func_06FBD0(object, 1.0f, 0);
        object->visual->scale = -1.0f;
        state->flag35 = 0;
        object->flags &= ~0x800u;
        state->countdown = 50.0f;
        state->flag37 = 0;
        break;
    case 1:
        object->motion = 0.0f;
        if (state->effect) {
            func_073680(state->effect);
            state->effect = 0;
        }
        for (i = 0; i < 2; i++) {
            clear_particle(&state->particles[i]);
            clear_particle(&state->secondary_particles[i]);
        }
        remove_proxy(&state->proxy);
        break;
    case 2:
        state->effect_id = func_14AF78(parameters->id, object, 0, 0, 0, 1.0f, 1.5f);
        func_06FBD0(object, 0.0f, 0);
        flags = object->flags;
        object->flags = flags & ~0xC00u;
        proxy = &object->state->proxy;
        if (proxy->index == 0xFFFFu) {
            flags = proxy_flags(object, flags, 0x1020u);
            if (func_0748A0(&first, &second, proxy->owner)) {
                bank = second.x - first.x > 8.0f || second.z - first.z > 8.0f;
                proxy->bank = bank;
                func_085E58(&D_001DE3F8[bank], proxy, &first, &second, flags);
            }
        }
        break;
    case 3:
        func_06FCA8(object, 1, 0, 1, 0.125f, 0.0f);
        object->visual->scale = 0.5f;
        object->triggered = 0;
        object->flags &= ~0x800u;
        state->flag34 = 0;
        proxy = &state->proxy;
        if (proxy->index == 0xFFFFu) {
            flags = proxy_flags(object, object->flags, 0x1420u);
            if (func_0748A0(&first, &second, proxy->owner)) {
                bank = second.x - first.x > 8.0f || second.z - first.z > 8.0f;
                proxy->bank = bank;
                func_085E58(&D_001DE3F8[bank], proxy, &first, &second, flags);
            }
        }
        break;
    }
    object->mode = mode;
}

/* USA LEVEL_16 links 1252 of 1196 bytes with pinned.
   290 differing words, first at +0x10.
   Verify the shared proxy-registration join and local helper bindings in
   LEVEL_16 and LEVEL_18. */
