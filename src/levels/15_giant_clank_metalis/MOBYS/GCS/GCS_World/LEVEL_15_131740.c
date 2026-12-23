/* RAC5 role
 * Symbol: func_131740
 * Name: BuildTieInstances
 * Kind: inferred
 * Subsystem: Rendering / Ties
 * Confidence: medium
 * Behavior: Builds the instance records of the static object classes of a
 *   world. It allocates the instance and group tables, writes for every placed
 *   object its matrix, center, radius, color, flags and light list, tracks the
 *   highest bounds number, sorts the instances of each class and stores one
 *   group per class that has any. It ends with the counts of both tables.
 * Evidence: func_0D4FE0 allocates with a file name and a line number,
 *   func_0E9728 unpacks the matrix, func_0EA938 moves the center through it,
 *   qsort uses func_130FE0 to order the 112-byte records and func_0294D8
 *   prepares the packet of a group. 64 bytes of the frame are reserved and
 *   unused. The meaning of the depth field that is cleared is inferred.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x131740, LEVEL_21.REL + 0x131740; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x131740 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    int id;
    u8 pad04[0x34 - 4];
    Vec3 min;
    Vec3 max;
} Bounds;
typedef struct {
    u8 pad00[8];
    Bounds *bounds;
} Definition;
typedef struct {
    u8 pad00[0x40];
    Definition *definition;
    u8 pad44[0x5C - 0x44];
    unsigned int color;
    u8 pad60;
    u8 flags;
    u8 lightCount;
    u8 pad63;
    u8 lights[1][8];
} Source;
typedef struct {
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 pos;
} Matrix43;
typedef struct {
    Matrix43 matrix;
    u16 flags;
    u16 depth[1];
    Vec3 center;
    float radius;
    unsigned int color;
    u8 pad48[0x58 - 0x48];
    Bounds *bounds;
    void *mover;
    Vec3 start;
    Source *source;
} Instance;
typedef struct {
    int unk00;
    unsigned int id;
    u8 pad08[8];
    Source *sources;
    int count;
} TieClass;
typedef struct {
    u8 pad00[0x24];
    TieClass *classes;
    int classCount;
    u8 pad2C[4];
    int instanceCount;
} World;
typedef struct {
    TieClass *tieClass;
    Instance *instances;
    int count;
    u8 packet[0xBC - 0xC];
} Group;
typedef struct {
    u8 pad00[0xE4];
    Instance *instances;
    int instanceCount;
    Group *groups;
    int groupCount;
    u8 padF4[4];
    int lastId;
    u8 padFC[0x1228 - 0xFC];
    int unk1228;
} Work;
typedef struct {
    u8 pad00[0xE0];
    Vec3 center;
    float radius;
} Model;
typedef struct {
    u8 pad00[0x1C];
    Model *model;
} ModelInfo;

extern World *D_0015B710;
extern Work D_002F3D20;
extern char D_00171590[];
extern char D_001715C0[];
extern float sqrtf(float x);
extern void *func_0D4FE0(int size, int a, char *file, int line);
extern ModelInfo *func_069970(int id);
extern void func_0E9728(Matrix43 *dst, Source *src);
extern void func_0EA938(Vec3 *dst, Matrix43 *m, Vec3 *v);
extern void func_0294D8(void *dst, ModelInfo *info, int mask);
extern void func_130EA8(void);
extern void qsort(void *base, int n, int size, int (*cmp)(const void *, const void *));
extern int func_130FE0(const void *a, const void *b);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Middle(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static inline float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static inline const float *MaxRef(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

static inline void SetSmall(Instance *p, u8 small)
{
    if (small)
        p->flags |= 0x80;
}

void func_131740(void)
{
    TieClass *cls;
    TieClass *end;
    Instance *inst;
    Instance *first;
    Group *group;

    D_002F3D20.instances = func_0D4FE0(D_0015B710->instanceCount * sizeof(Instance), 0, D_00171590, 0x16C);
    D_002F3D20.groups = func_0D4FE0(D_0015B710->classCount * sizeof(Group), 0, D_00171590, 0x16F);
    group = D_002F3D20.groups;
    inst = D_002F3D20.instances;
    cls = D_0015B710->classes;
    end = cls + D_0015B710->classCount;
    for (; cls != end; cls++) {
        if (cls->id != 0xFFFFFFFF) {
            ModelInfo *info;
            Model *model;
            Source *src;
            int i;
            int n;

            first = inst;
            info = func_069970(cls->id);
            model = info->model;
            src = cls->sources;
            i = cls->count;
            if (i > 0) {
                do {
                    float spare[16]; /* unused; the retail frame reserves these 64 bytes */
                    Vec3 center;
                    Vec3 half;
                    /* FAKEMATCH: the zero that retail puts into $a0 and never reads, the counter of a loop over one element that
                     * the compiler took away; in another register 3 of 320 words differ. */
                    register int view __asm__("$4");
                    int left;
                    Instance *next;
                    float radius;
                    float ly, lz, lx;
                    float scale;
                    Bounds *bounds;

                    bounds = src->definition->bounds;
                    func_0E9728(&inst->matrix, src);
                    Copy(&inst->start, &inst->matrix.pos);
                    inst->bounds = bounds;
                    inst->flags = src->flags & 0xFFFE;
                    inst->source = src;
                    inst->color = (src->color >> 1) & 0x7F7F7F7F;
                    if (bounds != 0) {
                        inst->flags |= 0x40;
                        Middle(&center, &bounds->min, &bounds->max);
                        Sub(&half, &center, &bounds->min);
                        radius = Length(&half.x);
                        D_002F3D20.lastId = Max(D_002F3D20.lastId, bounds->id);
                    } else {
                        Scale(&center, &model->center, 0.01f);
                        radius = model->radius * 0.01f;
                    }
                    lx = Length(&inst->matrix.x.x);
                    ly = Length(&inst->matrix.y.x);
                    lz = Length(&inst->matrix.z.x);
                    scale = *MaxRef(&lx, MaxRef(&ly, &lz));
                    func_0EA938(&inst->center, &inst->matrix, &center);
                    inst->radius = scale * radius;
                    if (inst->flags & 0x40) {
                        SetSmall(inst, inst->radius < 6.0f);
                        inst->mover = D_001715C0;
                    } else {
                        inst->mover = 0;
                    }
                    left = i - 1;
                    view = 0;
                    next = inst + 1;
                    /* FAKEMATCH: empty barrier; it keeps the zero that nobody reads and the address of the next record in a
                     * register of its own, as that removed loop left them; without it 73 of 320 words differ. */
                    __asm__ volatile("" : : "r"(view), "r"(next));
                    inst->depth[0] = 0;
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 66 of 320 words differ */
                        inst = next;
                    } while (0);
                    i = left;
                    src = (Source *)&src->lights[src->lightCount];
                } while (i > 0);
            }
            n = inst - first;
            if (n != 0) {
                qsort(first, n, sizeof(Instance), func_130FE0);
                group->tieClass = cls;
                group->instances = first;
                group->count = n;
                func_0294D8(group->packet, info, 0xFFFF);
                group++;
            }
        }
    }
    D_002F3D20.unk1228 = 0;
    D_002F3D20.instanceCount = inst - D_002F3D20.instances;
    D_002F3D20.groupCount = group - D_002F3D20.groups;
    func_130EA8();
}
