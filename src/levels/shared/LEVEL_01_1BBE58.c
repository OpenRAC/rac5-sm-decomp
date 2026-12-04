/* Restore the linked beam and register its world-space segment.
 * The original empty-table path delegates to teardown.
 * Preserve the original style masks and the allocator
 * result as the table index byte in both placements.
 * The actor pointer is passed unchanged by the producers.
 * Both layouts use the same beam pool stride.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct BeamTable BeamTable;
typedef struct PoolEntry PoolEntry;

typedef struct {
    char pad00[0x0C];
    int flag_c;
    int flag_10;
    int flag_14;
    char pad18[0x1C];
} BeamTemplate;

typedef struct {
    char pad00[4];
    BeamTemplate *templates;
    char pad08[0x37];
    unsigned char mode;
} BeamInfo;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[4];
    BeamInfo *info;
    unsigned char template_index;
    char pad45[0x1F];
    unsigned int flags;
} BeamOwner;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char registered_pool;
    BeamOwner *owner;
    Vec3 start;
    Vec3 end;
    unsigned char pool;
    char pad21;
    unsigned short style;
    char pad24[0x3C];
    unsigned char table_index;
} BeamState;

typedef struct {
    char pad00[0x2C];
    BeamTable *table;
    char pad30[0x0C];
    unsigned int link;
} BeamRecord;

typedef struct {
    char pad00[0x54];
    BeamRecord *record;
    BeamState *state;
    char pad5c[8];
    unsigned int flags;
} BeamActor;

struct PoolEntry {
    char storage[0x68];
};

extern PoolEntry D_0022F6F8[];
extern void func_07C670(BeamActor *actor, int notify);
extern int func_16CDE8(BeamTable *table, BeamActor *actor, int extra,
                      float near_distance, float far_distance);
extern void func_095270(PoolEntry *pool, unsigned short *handle,
                        Vec3 *start, Vec3 *end, unsigned int flags);

static __inline__ void add_position(Vec3 *out, const Vec3 *offset,
                                    const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

void func_1BBE58(void *object)
{
    BeamActor *actor = object;
    BeamRecord *record = actor->record;
    BeamState *state = actor->state;
    BeamOwner *owner;
    BeamInfo *info;
    BeamTemplate *entry;
    Vec3 start;
    Vec3 end;
    unsigned int flags;
    unsigned int style;
    unsigned int base_style;
    unsigned int without_primary;
    unsigned char pool;

    if (record->table == 0) {
        func_07C670(actor, 1);
        return;
    }
    state->table_index = func_16CDE8(record->table, actor, (int)record, 0.7f, 1.2f);
    record->link = 0;

    owner = state->owner;
    add_position(&start, &state->start, &owner->position);
    add_position(&end, &state->end, &owner->position);
    info = owner->info;
    entry = &info->templates[owner->template_index];
    flags = owner->flags;
    base_style = flags & 0x1420;
    without_primary = base_style | 1;
    style = base_style | 0x81;
    if (entry->flag_c == 0)
        style = without_primary;
    if (entry->flag_10 != 0)
        style |= 0x100;
    if (entry->flag_14 != 0)
        style |= 0x200;
    if (info->mode == 1)
        style |= 0x800;
    if ((flags >> 3) & 1)
        style |= 0x400;

    pool = state->pool;
    state->registered_pool = pool;
    func_095270(&D_0022F6F8[pool], &state->handle, &start, &end, style | state->style);
}
