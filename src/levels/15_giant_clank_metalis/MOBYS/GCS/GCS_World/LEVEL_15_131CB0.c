/* RAC5 role
 * Symbol: func_131CB0
 * Name: UpdateRoomLights
 * Kind: inferred
 * Subsystem: Graphics / Lighting
 * Confidence: medium
 * Behavior: Updates the records of the current room, which look like point
 *   lights. When the room's light group changes, it recomputes the position of
 *   every light that the old group does not share, relative to the world
 *   origin. It then moves each light by the given offset, tests it against a
 *   plane and a far distance, fades the alpha of its color between two
 *   distances and sets its visible flag. Visible lights within 300 units go
 *   either into one cell of a 16 by 8 grid, with at most 64 records, or into
 *   the global list of at most 256 records.
 * Evidence: Accepted code that recomputes fade ramps and that updates a
 *   camera position uses the same state D_002F3D20. D_002A8B68 selects the
 *   group through a byte table, and the record counts are checked against 64
 *   and 256 here. That the records are point lights is inferred from their
 *   color, radius and distance fade; no name confirms it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x131CB0, LEVEL_21.REL + 0x131CB0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x131CB0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float radius;
    int kind;
    void *source;
} Record;

typedef struct {
    Record *records;
    int count;
} Cell;

typedef struct {
    char pad00[0x24];
    Vec3 pos;
    unsigned short flags;
    char pad32[2];
    Vec3 center;
    float radius;
    unsigned int color;
    char pad48[0x14];
    int link;
    Vec3 origin;
} Light;

typedef struct {
    char pad00[8];
    Light **lights;
    int count;
    char pad10[4];
} Group;

typedef struct {
    Vec3 axis_x;
    Vec3 axis_y;
    Vec3 normal;
    char pad24[0xD4];
    Cell *cells;
} Grid;

typedef struct {
    char pad00[0x3C];
    Vec3 origin;
    char pad48[0x30];
    Grid grid;
    Record *records;
    int record_count;
    char pad17C[0x1C];
    Group *groups;
    char pad19C[4];
    unsigned char *group_of_room;
    Group *current;
} Lighting;

#define GRID_MIN_X -96.0f
#define GRID_MIN_Y -48.0f

extern Lighting D_002F3D20;
extern int D_002A8B68;
extern float D_0015DF9C;
extern float D_0015DFA0;

extern float sqrtf(float x);

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Store(Record *record, const Vec3 *pos, void *source, float radius, int kind)
{
    record->pos = *pos;
    record->radius = radius;
    record->kind = kind;
    record->source = source;
}

static __inline__ void AddToGrid(Grid *grid, const Vec3 *pos, void *source, float radius, int kind)
{
    int x = (int)((Dot(pos, &grid->axis_x) - GRID_MIN_X) * 0.0833333358168602f);
    int y = (int)((Dot(pos, &grid->axis_y) - GRID_MIN_Y) * 0.0833333358168602f);
    Cell *cell;

    if ((x < 0 || x >= 16) | (y < 0) | (y >= 8))
        return;
    cell = &grid->cells[y * 16 + x];
    if (cell->count < 64) {
        Store(&cell->records[cell->count], pos, source, radius, kind);
        cell->count++;
    }
}

static __inline__ void AddToList(const Vec3 *pos, void *source, float radius, int kind)
{
    if (D_002F3D20.record_count < 256) {
        Store(&D_002F3D20.records[D_002F3D20.record_count], pos, source, radius, kind);
        D_002F3D20.record_count++;
    }
}

static __inline__ void SetGroup(Group *group)
{
    Group *current = D_002F3D20.current;
    const Vec3 *origin;

    if (group == current)
        return;
    origin = &D_002F3D20.origin;
    if (current != 0) {
        Light **light = current->lights;
        Light **end = light + current->count;

        for (; light != end; light++)
            (*light)->flags |= 0x100;
    }
    {
        Light **light = group->lights;
        Light **end = light + group->count;

        for (; light != end; light++) {
            Light *item = *light;

            if (!(item->flags & 0x100))
                Sub(&item->pos, &item->origin, origin);
        }
    }
    if (current != 0) {
        Light **light = current->lights;
        Light **end = light + current->count;

        for (; light != end; light++)
            (*light)->flags &= ~0x100;
    }
    D_002F3D20.current = group;
}

void func_131CB0(const Vec3 *offset)
{
    Group *group = &D_002F3D20.groups[D_002F3D20.group_of_room[Max(D_002A8B68, 0)]];
    float far, scale;
    float nx, ny, nz;
    float ox, oy, oz;
    Light **light;
    Light **end;

    SetGroup(group);
    far = D_0015DF9C;
    scale = 1.0f / (far - D_0015DFA0);
    nx = D_002F3D20.grid.normal.x;
    ny = D_002F3D20.grid.normal.y;
    nz = D_002F3D20.grid.normal.z;
    ox = offset->x;
    oy = offset->y;
    oz = offset->z;
    light = group->lights;
    end = light + group->count;
    for (; light != end; light++) {
        Light *item = *light;
        float x = ox + item->pos.x;
        float y = oy + item->pos.y;
        float z = oz + item->pos.z;
        float radius;
        float square;
        float side;
        float distance;
        unsigned short flags;

        radius = item->radius;
        square = x * x + y * y + z * z;
        item->pos.x = x;
        item->pos.y = y;
        item->pos.z = z;
        side = (x + item->center.x) * nx + (y + item->center.y) * ny + (z + item->center.z) * nz + radius;
        distance = sqrtf(square) - radius;
        flags = item->flags & ~1;
        if (distance < far && side > 0.0f) {
            unsigned int color = item->color;

            if (distance > D_0015DFA0)
                color = (color & 0xFFFFFF) | ((int)((far - distance) * scale * 255.89999389648438f) << 24);
            else
                color |= 0xFF000000;
            item->color = color;
            flags |= 1;
        }
        item->flags = flags;
        if (distance < 300.0f && (flags & 0x41) == 0x41) {
            Vec3 pos;

            Add(&pos, &item->pos, &item->center);
            if (flags & 0x80)
                AddToGrid(&D_002F3D20.grid, &pos, &item->link, item->radius, 2);
            else
                AddToList(&pos, &item->link, item->radius, 2);
        }
    }
}
