/* RAC5 role
 * Symbol: func_0F9EA8
 * Name: RegisterObjectOnPath
 * Kind: inferred
 * Subsystem: Giant Clank / Path and object visibility
 * Confidence: medium
 * Behavior: Copies a placement matrix and scale into a record and finds the
 *   path segment nearest to the object. From there it steps back while the
 *   segment distance minus the scaled object radius stays under the cull
 *   distance, and forward while the squared distance stays under the squared
 *   cull distance. It stores both segment indices, the class pointer and a
 *   value read from the path at the nearest point, and pushes the record on
 *   the list of the lowest segment.
 * Evidence: func_12FFA0 is an accepted search for the item with the smallest
 *   squared distance in the same 56-byte segment table, and func_133D80
 *   returns a level global used here as distance limit. That the list serves
 *   visibility is an inference from the cull test.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F9EA8, LEVEL_21.REL + 0x0F9EA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F9EA8 */
typedef struct Record Record;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    char pad_0C[0x28];
    Record *records;
} Segment;

typedef struct {
    Segment *segments;
    int count;
} Path;

typedef struct {
    char pad_00[0x2C];
    float radius;
    char pad_30[0xC4];
} ObjectClass;

typedef struct {
    float rows[4][4];
    float scale;
    float unk_44[3];
} Placement;

struct Record {
    Record *next;
    char pad_04[0x08];
    Placement placement;
    ObjectClass *object_class;
    int first;
    int last;
    float path_value;
};

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x08];
    unsigned char class_index;
} Object;

typedef struct {
    int index;
    float time;
} PathPoint;

typedef struct {
    int unk_00;
    Path path;
    char pad_0C[0x4408C];
    ObjectClass *classes;
} World;

extern World D_002A8B58;

extern float sqrtf(float x);
extern float func_133D80(void);
extern void func_12FDF8(PathPoint *point, int index);
extern void func_12FFA0(PathPoint *point, Path *path, Vec3 *pos);
extern float func_130100(Path *path, PathPoint *point);

static __inline__ void Sub3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Distance(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

void func_0F9EA8(Record *record, Object *object, Placement *placement)
{
    Path *path = &D_002A8B58.path;
    Segment *segments = path->segments;
    int count = path->count;
    float cull = func_133D80();
    float cull_squared = cull * cull;
    PathPoint nearest;
    Vec3 *pos;
    ObjectClass *object_class;
    float radius;
    Segment *low;
    Segment *high;
    Segment *end;
    int first;

    record->placement = *placement;
    pos = &object->pos;
    func_12FDF8(&nearest, -1);
    func_12FFA0(&nearest, path, pos);
    object_class = &D_002A8B58.classes[object->class_index];
    radius = placement->scale * object_class->radius;
    low = &segments[nearest.index];
    if (low != segments) {
        do {
            if (Distance(&low->pos, pos) - radius >= cull) {
                break;
            }
            low--;
        } while (low != segments);
    }
    first = low - segments;
    high = &segments[nearest.index + 1];
    end = &segments[count];
    for (; high != end; high++) {
        Vec3 offset;

        Sub3(&offset, pos, &high->pos);
        if (LengthSquared(&offset) >= cull_squared) {
            break;
        }
    }
    record->object_class = object_class;
    record->first = first;
    record->last = high - segments;
    record->path_value = func_130100(path, &nearest);
    record->next = low->records;
    low->records = record;
}
