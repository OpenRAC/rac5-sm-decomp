/* RAC5 role
 * Symbol: func_19B930
 * Name: Lvl07Platform_Activate
 * Kind: descriptive
 * Subsystem: Moby / Lvl07Platform
 * Confidence: high
 * Behavior: Activate callback of the platform. It clears the runtime record,
 *   turns the references stored in the definition into addresses, and returns
 *   0 when a required object is missing. It then enters the platform into the
 *   collision grid, looks up the actor list with id 0x8A517B, and rebuilds the
 *   world matrix of its model scaled by a constant vector and placed at the
 *   height D_0021D078. The start flag D_0021D081 is cleared unless D_0021D080
 *   is set. Returns 1 on success.
 * Evidence: The class callback table binds this address as
 *   Lvl07Platform::activate. D_0021B094 is the load address added to stored
 *   references, func_083F28 fills the bounds of an object and func_0970F8 adds
 *   a node to one of the grids of D_00244FF8. func_1275D8 fills the second
 *   matrix of the model from the first. The meaning of the four pairs of
 *   linked objects is only partly known from the update callback.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19B930; one complete USA placement
 */

/* LEVEL_07.REL:0x19B930 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    int word00;
    Mat4 world;
    Mat4 inverse;
} Pose;

typedef struct {
    char pad00[0x0C];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned int first[2];
    unsigned int second[2];
    unsigned int volume;
    unsigned int leader;
    unsigned int third[2];
    unsigned int fourth[2];
    unsigned int pose;
    unsigned int target;
    unsigned int path;
} Platform;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char far;
    Object *owner;
    float step;
    float velocity;
    float scale;
    Entry *actors;
    char pad18[8];
} Node;

struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char index;
    char pad45[0x0F];
    Platform *platform;
    Node *node;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x0E];
    unsigned char group;
    unsigned char subgroup;
};

typedef struct {
    char pad00[0x68];
} Grid;

extern unsigned int D_0021B094;
extern Table *D_0021B090;
extern unsigned int D_0021D06C;
extern unsigned int D_0021D070;
extern unsigned int D_0021D074;
extern float D_0021D078;
extern unsigned char D_0021D080;
extern unsigned char D_0021D081;
extern Vec3 D_00239740;
extern Grid D_00244FF8[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0970F8(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_1275D8(float *dst, float *m);

static inline int Rebase(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021B094 + *slot;
    return 1;
}

static inline int Resolve(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *linked;

    if (offset == 0)
        return 0;
    linked = (Object *)(D_0021B094 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)linked;
    return 1;
}

static inline unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag0C == 0)
        flags = plain;
    if (entry->flag10 != 0)
        flags |= 0x100;
    if (entry->flag14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void RegisterNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_0970F8(&D_00244FF8[far], node, &low, &high, flags);
    }
}

static inline void SetupNode(Node *node, Object *object)
{
    node->kind = 2;
    node->handle = 0xFFFF;
    node->owner = object;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_0021B090;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static inline void CopyMat(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static inline void ScaleRow(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

static inline void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static inline void ScaleMat(Mat4 *d, Mat4 *s, Vec3 *k)
{
    ScaleRow(d->m, s->m, k->x);
    ScaleRow(d->m + 4, s->m + 4, k->y);
    ScaleRow(d->m + 8, s->m + 8, k->z);
    Copy4(d->m + 12, s->m + 12);
}

int func_19B930(Object *object)
{
    Platform *platform = object->platform;
    Node *node = object->node;
    unsigned int i;

    memset(node, 0, sizeof(Node));
    if (!Rebase(&platform->volume))
        return 0;
    if (!Resolve(&platform->leader))
        return 0;
    if (!Resolve(&platform->target))
        return 0;
    D_0021D06C = 2;
    D_0021D070 = 2;
    for (i = 0; i < D_0021D06C; i++) {
        if (!Resolve(&platform->first[i]))
            return 0;
    }
    for (i = 0; i < D_0021D070; i++) {
        if (!Resolve(&platform->second[i]))
            return 0;
    }
    for (i = 0; i < D_0021D074; i++) {
        if (!Resolve(&platform->third[i]))
            return 0;
        if (!Resolve(&platform->fourth[i]))
            return 0;
    }
    if (!Rebase(&platform->pose))
        return 0;
    if (!Rebase(&platform->path))
        return 0;
    SetupNode(node, object);
    RegisterNode(node, NodeFlags(object) | 0x1000);
    node->actors = FindEntry(0x8A517B);
    node->scale = 1.0f;
    object->group = 30;
    object->subgroup = 50;
    {
        Mat4 m;
        Vec3 scale;
        Pose *pose = (Pose *)platform->pose;
        Mat4 *world = &pose->world;

        CopyMat(m.m, world->m);
        m.m[13] = D_0021D078;
        scale = D_00239740;
        ScaleMat(world, &m, &scale);
        func_1275D8(pose->inverse.m, world->m);
    }
    if (!D_0021D080)
        D_0021D081 = 0;
    return 1;
}
