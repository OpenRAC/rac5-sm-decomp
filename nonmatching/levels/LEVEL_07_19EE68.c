/* LEVEL_07.REL [0x19EE68, 0x19F298). Pinned link: 1080/1072 bytes, first differing word +0x38.
 * Revisit branch layout for the reference fixups and the pointer-walk loop.
 */
typedef struct Actor Actor;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
} Rec;

typedef struct {
    Rec record;
    char pad18[4];
} Emitter;

typedef union {
    unsigned int offset;
    Actor *actor;
} ActorReference;

typedef struct {
    unsigned int first;
    unsigned int second;
    ActorReference linked;
    ActorReference linked_secondary;
    unsigned int checkpoint;
    ActorReference target_first;
    ActorReference target_second;
} Parameters;

typedef struct {
    char pad00[0xC];
    int field0C;
    int field10;
    int field14;
    char pad18[0x1C];
} Variant;

typedef struct {
    char pad00[4];
    Variant *variants;
    char pad08[0x37];
    unsigned char field3F;
} Model;

typedef struct {
    int active;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Actor *owner;
    int link;
    char pad18[0xC];
    Vec3 position;
    Vec3 rotation;
    char pad3C[0x10];
    Emitter emitters[2];
    char pad84[4];
    unsigned char stored_mode;
    char pad89[3];
} State;

typedef struct {
    char bytes[0x68];
} GeometryEntry;

struct Actor {
    char pad00[0x20];
    Vec4 position;
    Vec4 rotation;
    Model *model;
    unsigned char variant;
    unsigned char state;
    char pad46[0xE];
    Parameters *parameters;
    State *data;
    char pad5C[8];
    unsigned int flags;
};

extern unsigned int D_0021B094;
extern unsigned char D_0020A46C;
extern GeometryEntry D_00244FF8[];
extern float D_00239E90[2];
extern float D_00239E98[2];
extern float D_00239EA0[2];
extern float D_00239EA8[2];

extern void *memset(void *destination, int value, unsigned int size);
extern void func_0277E0(int index, unsigned char set, unsigned char clear);
extern int func_083F28(void *min, void *max, void *actor);
extern void func_0973F8(GeometryEntry *entry, State *data, Vec4 *min,
                        Vec4 *max, unsigned int flags);
extern void func_0EB7D8(Rec *p, float a, float b, float c, float d);
extern void func_19FBE8(Actor *actor, int mode);

static inline int rebase(unsigned int *field)
{
    unsigned int offset = *field;

    if (offset == 0)
        return 0;
    *field = D_0021B094 + offset;
    return 1;
}

static inline int rebase_actor(ActorReference *field)
{
    unsigned int offset = field->offset;
    Actor *linked;

    if (offset == 0)
        return 0;
    linked = (Actor *)(D_0021B094 + offset);
    if (linked->model == 0) {
        field->actor = 0;
        return 0;
    }
    field->actor = linked;
    return 1;
}

static inline void copy_xyz(Vec3 *out, const Vec4 *source)
{
    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
}

int func_19EE68(Actor *actor)
{
    Parameters *parameters = actor->parameters;
    State *data = actor->data;
    Variant *variant;
    Vec4 minimum, maximum;
    unsigned int flags, previous_flags;
    int mode, remaining;
    Emitter *emitter;
    const float *a, *b, *c, *d;

    if (!rebase(&parameters->first) ||
        !rebase(&parameters->second) ||
        !rebase_actor(&parameters->linked) ||
        !rebase_actor(&parameters->linked_secondary) ||
        !rebase(&parameters->checkpoint) ||
        !rebase_actor(&parameters->target_first) ||
        !rebase_actor(&parameters->target_second))
        return 0;

    parameters->linked.actor->flags |= 0x10;
    previous_flags = actor->flags;
    actor->flags = previous_flags | 0x1000;
    mode = 2;

    if (D_0020A46C) {
        parameters->target_first.actor->state = 0;
        parameters->target_first.actor->flags |= 0x20;
        func_0277E0(0x8A, 0, 0xFF);
        parameters->target_second.actor->state = 0;
        parameters->target_second.actor->flags |= 0x20;
        func_0277E0(0x8B, 0, 0xFF);
    } else if (data->stored_mode == 0) {
        actor->flags = previous_flags & ~0x1000u;
        mode = 1;
    }

    memset(data, 0, sizeof(*data));
    copy_xyz(&data->position, &actor->position);
    copy_xyz(&data->rotation, &actor->rotation);
    data->kind = 2;
    data->owner = actor;
    data->link = 0;
    data->active = 0;

    variant = &actor->model->variants[actor->variant];
    flags = (actor->flags & 0x1420u) | 1u;
    if (variant->field0C)
        flags |= 0x80;
    if (variant->field10)
        flags |= 0x100;
    if (variant->field14)
        flags |= 0x200;
    if (actor->model->field3F == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;
    if (func_083F28(&minimum, &maximum, actor)) {
        int far = maximum.x - minimum.x > 8.0f || maximum.z - minimum.z > 8.0f;

        data->far = far;
        func_0973F8(&D_00244FF8[far], data, &minimum, &maximum, flags);
    }
    emitter = data->emitters;
    a = D_00239E90;
    b = D_00239E98;
    c = D_00239EA0;
    d = D_00239EA8;
    remaining = 2;
    do {
        func_0EB7D8(&emitter->record, *a++, *b++, *c++, *d++);
        emitter++;
    } while (--remaining != 0);

    func_19FBE8(actor, mode);
    return 1;
}
