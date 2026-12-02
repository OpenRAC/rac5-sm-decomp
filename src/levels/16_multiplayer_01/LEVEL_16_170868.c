typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0xc];
    int solid;
    int mask1;
    int mask2;
    unsigned char reserved_18[0x1c];
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    ModelPart *parts;
    unsigned char reserved_08[0x37];
    unsigned char type;
} Model;

typedef struct {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3c[4];
    Model *model;
    unsigned char part;
    unsigned char reserved_45[0x1f];
    unsigned int flags;
} LinkedActor;

typedef struct {
    unsigned char reserved_00[3];
    unsigned char activeRegion;
    LinkedActor *owner;
    Vec3 minOffset;
    Vec3 maxOffset;
    unsigned char region;
    unsigned char reserved_21;
    unsigned short extraFlags;
} Query;

typedef struct {
    float distance;
    unsigned char reserved_04[0x1c];
} Tuning;

typedef struct {
    unsigned char data[0x68];
} Region;

static __inline__ void add_position(Vec3 *out, const Vec3 *offset, const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

typedef struct {
    Query query;
    unsigned char reserved_24[0x3c];
    float distance;
} Runtime;

typedef struct {
    float f[16];
} Block;

typedef struct {
    Block b;
    char pad[16];
} Row;

typedef struct {
    Row matrix_row;
    unsigned char reserved_50[8];
    Runtime *runtime;
} Actor;

extern int D_001D04A0;
extern Tuning D_001CECD0[];
extern Region D_001DE3F8[];

extern void func_016CE8(Row *dst);
extern void func_16FB28(void *actor, int state);
extern void func_085E58(Region *region, Query *query, Vec3 *min, Vec3 *max,
                        unsigned int flags);

void func_170868(void *arg)
{
    Actor *actor = arg;
    Runtime *runtime = actor->runtime;
    Query *query = &runtime->query;
    LinkedActor *owner;
    Model *model;
    ModelPart *part;
    Vec3 min, max;
    unsigned int flags;
    unsigned char region;

    func_016CE8(&actor->matrix_row);
    func_16FB28(actor, 1);
    runtime->distance = D_001CECD0[D_001D04A0 - 16].distance;
    owner = query->owner;
    add_position(&min, &query->minOffset, &owner->position);
    add_position(&max, &query->maxOffset, &owner->position);
    model = owner->model;
    part = &model->parts[owner->part];
    flags = (owner->flags & 0x1420u) | 1u | (part->solid ? 0x80u : 0u);
    if (part->mask1)
        flags |= 0x100u;
    if (part->mask2)
        flags |= 0x200u;
    if (model->type == 1)
        flags |= 0x800u;
    if ((owner->flags >> 3) & 1u)
        flags |= 0x400u;
    region = query->region;
    query->activeRegion = region;
    func_085E58(&D_001DE3F8[region], query, &min, &max, flags | query->extraFlags);
}
