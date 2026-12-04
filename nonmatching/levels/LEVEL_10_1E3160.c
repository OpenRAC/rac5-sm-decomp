/* USA LEVEL_10 [0x1E3160, 0x1E32F8).
 *
 * The pinned GNU EE link is 408 bytes with 23 differing words, first at
 * +0x74. Retry with evidence for the vector-pointer live ranges and the
 * class flag mask construction after the transition call.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[0x0C];
    unsigned int flags_0C;
    unsigned int flags_10;
    unsigned int flags_14;
    char unknown_18[0x1C];
} Part;

typedef struct {
    char unknown_00[4];
    Part *parts;
    char unknown_08[0x37];
    unsigned char mode;
} Class;

typedef struct {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3C[4];
    Class *type;
    unsigned char part;
    char unknown_45[0x1F];
    unsigned int flags;
} Target;

typedef struct {
    unsigned short id;
    unsigned char unknown_02;
    unsigned char category;
    Target *target;
    Vec3 lower;
    Vec3 upper;
    unsigned char next_category;
    unsigned char unknown_21;
    unsigned short flags;
} Proxy;

typedef struct Actor Actor;

typedef struct {
    char unknown_00[4];
    void (*on_transition)(Actor *, int);
} StateMethods;

typedef struct {
    StateMethods *methods;
    Proxy proxy;
    char unknown_28[0x41];
    unsigned char slot;
} State;

typedef struct {
    char unknown_00[0x30];
    void *slots;
    void *linked;
} Config;

struct Actor {
    char unknown_00[0x45];
    unsigned char mode;
    char unknown_46[0x0E];
    Config *config;
    State *state;
};

extern int func_16A450(void *slots, Actor *actor, Config *payload, float, float);
extern void func_0955E0(char *list, Proxy *proxy, Vec3 *lower, Vec3 *upper,
                        unsigned int flags);
extern char D_00238AF8[][0x68];

static __inline__ void Add3(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->x + right->x;
    out->y = left->y + right->y;
    out->z = left->z + right->z;
}

void func_1E3160(Actor *actor)
{
    Config *config = actor->config;
    State *state = actor->state;
    Proxy *proxy;
    Target *target;
    Class *type;
    Part *part;
    Vec3 lower;
    Vec3 upper;
    unsigned int flags;
    unsigned int base;
    unsigned int category;
    unsigned char mode;

    if (actor->mode != 6)
        state->slot = func_16A450(config->slots, actor, config, 0.6f, 0.6f);
    mode = actor->mode;
    actor->mode = 0xFF;
    state->methods->on_transition(actor, mode);

    proxy = &state->proxy;
    target = proxy->target;
    Add3(&lower, &proxy->lower, &target->position);
    Add3(&upper, &proxy->upper, &target->position);
    type = target->type;
    part = &type->parts[target->part];
    base = target->flags & 0x1420;
    flags = base | 0x81;
    if (part->flags_0C == 0)
        flags = base | 1;
    if (part->flags_10 != 0)
        flags |= 0x100;
    if (part->flags_14 != 0)
        flags |= 0x200;
    if (type->mode == 1)
        flags |= 0x800;
    if ((target->flags >> 3) & 1)
        flags |= 0x400;

    category = proxy->next_category;
    proxy->category = category;
    func_0955E0(D_00238AF8[category], proxy, &lower, &upper, flags | proxy->flags);
    config->linked = 0;
}
