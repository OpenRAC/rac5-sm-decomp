/* USA LEVEL_03.REL 0x1C1BB0, 776-byte Skyboarder01 initializer.
 * The pinned GNU EE route links 776 bytes with 191 differing words at the
 * representative, starting at +0x00 in the frame. Reopen with a measured
 * setup and guard schedule and a review of the status helper ABI at the
 * LEVEL_22 and LEVEL_23 placements.
 */
typedef struct Object Object;

typedef union ObjectRef {
    unsigned int offset;
    Object *target;
} ObjectRef;

typedef union PathRef {
    unsigned int offset;
    const struct Path *target;
} PathRef;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct BoardConfig {
    PathRef path;
    ObjectRef linked;
    unsigned char standalone;
    unsigned char requirement;
    unsigned char pad_0A;
    unsigned char variant;
    float speed;
    float rate_a[4];
    float rate_b[4];
} BoardConfig;

struct Path {
    char pad_00[0x16];
    unsigned char kind;
};

typedef struct Proxy {
    unsigned int next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    unsigned int previous;
} Proxy;

typedef struct Runtime {
    char pad_00[0x7C];
    int index_7C;
    char pad_80[0x30];
    unsigned int value_B0;
    char pad_B4[8];
    unsigned int value_BC;
    unsigned int value_C0;
    int index_C4;
    char pad_C8[4];
    float factor;
    unsigned int value_D0;
    unsigned int value_D4;
    unsigned int value_D8;
    char pad_DC[0xC];
    Proxy proxy;
    unsigned int proxy_flags;
} Runtime;

typedef struct ModelSection {
    char pad_00[0xC];
    void *shape_0C;
    void *shape_10;
    void *shape_14;
    char pad_18[0x1C];
} ModelSection;

typedef struct Model {
    char pad_00[4];
    ModelSection *sections;
    char pad_08[0x37];
    unsigned char flags_3F;
} Model;

typedef struct CollisionPool {
    char pad_00[0x68];
} CollisionPool;

struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char section_index;
    unsigned char mode;
    unsigned char pad_46;
    unsigned char variant;
    char pad_48[0xC];
    BoardConfig *config;
    Runtime *runtime;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char value_76;
};

extern char *D_0021F414;
extern CollisionPool D_0024A578[];
extern int func_1342E0(void);
extern int func_081B70(void *lower, void *upper, void *object);
extern void func_0951A0(CollisionPool *pool, Proxy *proxy, Vec4 *lower,
                       Vec4 *upper, unsigned int flags);
extern void func_1C2F50(Object *object, unsigned char current_mode,
                       unsigned char new_mode);

static __inline__ int resolve_link(ObjectRef *ref)
{
    Object *object;

    if (ref->offset == 0)
        return 0;
    object = (Object *)(D_0021F414 + ref->offset);
    if (object->model == 0) {
        ref->target = 0;
        return 0;
    }
    ref->target = object;
    return 1;
}

int func_1C1BB0(Object *object)
{
    Runtime *runtime = object->runtime;
    BoardConfig *config = object->config;
    Proxy *proxy;
    ModelSection *section;
    unsigned int flags;
    unsigned int pool;
    int have_path;
    int i;
    Vec4 lower;
    Vec4 upper;

    runtime->proxy.previous = 0;
    if (!config->standalone && func_1342E0() == 0)
        return -1;
    have_path = config->path.offset != 0;
    if (have_path)
        config->path.target = (const struct Path *)(D_0021F414 + config->path.offset);
    if (!config->standalone && (!have_path || config->path.target->kind != 3))
        return 0;
    if (!resolve_link(&config->linked) && !config->standalone)
        return 0;

    proxy = &runtime->proxy;
    proxy->kind = 2;
    proxy->owner = object;
    proxy->previous = 0;
    proxy->next = 0;
    section = &object->model->sections[object->section_index];
    flags = (object->flags & 0x1420) | 1;
    if (section->shape_0C != 0)
        flags |= 0x80;
    if (section->shape_10 != 0)
        flags |= 0x100;
    if (section->shape_14 != 0)
        flags |= 0x200;
    if (object->model->flags_3F == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    runtime->proxy_flags = flags;
    object->flags |= 0x1400;
    runtime->proxy_flags |= 0x1408;
    if (config->standalone)
        runtime->proxy_flags |= 0x10;
    flags = runtime->proxy_flags;
    if (func_081B70(&lower, &upper, proxy->owner)) {
        pool = 8.0f < upper.x - lower.x || 8.0f < upper.z - lower.z;
        proxy->pool = pool;
        func_0951A0(&D_0024A578[pool], proxy, &lower, &upper, flags);
    }

    object->flags |= 0x40;
    config->speed *= 0.033333335f;
    for (i = 0; i < 4; ++i) {
        config->rate_a[i] *= 0.033333335f;
        config->rate_b[i] *= 0.033333335f;
    }

    runtime->index_C4 = -1;
    if (config->standalone)
        func_1C2F50(object, object->mode, 2);
    else
        func_1C2F50(object, object->mode, 0);

    runtime->index_7C = -1;
    object->value_76 = 0;
    runtime->factor = 1.0f;
    runtime->value_D8 = 0;
    runtime->value_BC = 0;
    runtime->value_C0 = 0;
    runtime->value_D0 = 0;
    runtime->value_D4 = 0;
    runtime->value_B0 = 0;
    if (config->variant != 0)
        object->variant = config->variant;
    return 1;
}
