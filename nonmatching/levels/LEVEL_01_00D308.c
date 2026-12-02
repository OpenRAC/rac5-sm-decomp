/* USA LEVEL_01.REL:0x00D308. Retained C candidate.
 * GCC pinned, GNU EE assembler, -O2 -G0.
 * 600 bytes against 672 retail bytes, 162 differing words from the entry.
 * Reopen with the complete work-record type and the original candidate dispatch layout.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec;

typedef struct {
    char prefix[0x0c];
    Vec point;
    Vec start;
    char fields_24[8];
    Vec normal;
    float result_38;
    float result_3c;
} Query;

typedef struct {
    char prefix[0x5c];
    Vec lower;
    Vec upper;
    Vec correction;
    Vec hit_point;
    char field_8c[4];
    float hit_90;
    float hit_94;
    Vec fallback_point;
    char field_a4[4];
    float fallback_a8;
    float fallback_ac;
    Vec hit_normal;
    float hit_distance;
    char fields_c0[0x14];
} QueryWork;

typedef struct {
    unsigned char kind;
    char pad_01[3];
    void *argument;
} Hook;

typedef struct {
    char pad_00[0x0c];
    const Hook *hook;
    char pad_10[4];
    void *geometry;
    char pad_18[0x1c];
} GeometryEntry;

typedef struct {
    char pad_00[4];
    const GeometryEntry *entries;
    void *geometry;
} GeometryTable;

typedef struct {
    char fields[0x40];
    const GeometryTable *table;
    unsigned char index;
} Object;

typedef struct {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    Object *object;
} Node;

typedef struct {
    char fields[0x68];
} Region;

extern Region D_0022F6F8[2];
extern Node **D_0022F7C8;
extern void func_00C518(QueryWork *, Query *);
extern unsigned int func_110D08(void);
extern void func_00C860(QueryWork *, Query *, void *);
extern int func_095AA0(Node **, Region *, Vec *, Vec *, int, int);
extern void func_00CCA0(QueryWork *, Query *, void *, Object *);
extern void func_00D090(QueryWork *, Query *, void *, unsigned int, Object *);

int func_00D308(Query *query, int include, int exclude)
{
    QueryWork work;
    Region *region;
    Node **cursor;
    Node **end;
    Node *node;
    Object *object;
    const GeometryEntry *entry;
    const Hook *hook;
    void *geometry;

    func_00C518(&work, query);
    if (func_110D08() != 0)
        func_00C860(&work, query, (void *)func_110D08());

    end = D_0022F7C8;
    for (region = D_0022F6F8; region < D_0022F6F8 + 2; region++) {
        end += func_095AA0(end, region, &work.lower, &work.upper, include, exclude);
    }

    cursor = D_0022F7C8;
    end = cursor + (end - cursor);
    for (; cursor != end; cursor++) {
        node = *cursor;
        hook = 0;
        if (node->kind == 2) {
            object = node->object;
            entry = &object->table->entries[object->index];
            geometry = entry->geometry;
            hook = entry->hook;
        } else if (node->kind == 3 || node->kind == 4) {
            object = node->object;
            geometry = object->table->geometry;
        } else {
            continue;
        }

        if (geometry != 0) {
            func_00CCA0(&work, query, geometry, object);
        } else if (hook != 0) {
            func_00D090(&work, query, hook->argument, hook->kind, object);
        }
    }

    if (work.hit_distance != 1.0e30f) {
        query->start.x += work.correction.x;
        query->start.y += work.correction.y;
        query->start.z += work.correction.z;
        query->point = work.hit_point;
        query->result_38 = work.hit_90;
        query->result_3c = work.hit_94;
        query->normal = work.hit_normal;
        return 1;
    }
    query->point = work.fallback_point;
    query->result_38 = work.fallback_a8;
    query->result_3c = work.fallback_ac;
    return 0;
}
