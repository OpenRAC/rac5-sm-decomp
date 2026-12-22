/* RAC5 role
 * Symbol: func_104CA8
 * Name: LaunchScheduledShots
 * Kind: descriptive
 * Subsystem: Weapons / Projectile launchers
 * Confidence: medium
 * Behavior: Counts down the timer of a launch schedule and starts every shot
 *   that is due. Each shot takes the next cell of a grid, adds a random offset
 *   between two limits, and moves the result through the transform of the
 *   launcher. It also gets a random target point inside a box around a center,
 *   a random size and a random wait until the next shot, and is started
 *   through the handler of its type. Returns 0 when the schedule was already
 *   finished, otherwise 1.
 * Evidence: The filled record has the layout that LEVEL_15:101BC8 reads
 *   (owner, index, count, type, position, size, range, configuration), and
 *   func_0F8718 calls the handler of the type. The random values come from the
 *   generator with 127773, 16807 and 2836. That the third argument is a
 *   surface normal is only a guess from its place in the target record, and
 *   the launcher class is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x104CA8, LEVEL_21.REL + 0x104CA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x104CA8 */
extern int rand(void);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 pos;
} Transform;

typedef struct {
    int columns;
    int rows;
} Grid;

typedef struct {
    Vec3 offset;
    float interval;
    float size;
} Limits;

typedef struct {
    int kind;
    Vec3 target;
    Vec3 normal;
} Path;

typedef struct {
    Path *path;
    int b;
    int c;
} Range;

typedef struct {
    char pad00[4];
    Grid *grid;
    char pad08[8];
    int type;
    Vec3 position;
    char pad20[4];
    float size;
    Range *range;
    void *config;
    char pad30[4];
    Limits min;
    char pad48[0xC];
    Limits max;
    char pad68[8];
    Vec3 rotation;
    Vec3 scale;
    float intervalScale;
    float sizeScale;
    float interval;
} Launcher;

typedef struct {
    char pad00[4];
    float timer;
    int count;
    int limit;
} Schedule;

typedef struct {
    Launcher *launcher;
    void *owner;
    int slot;
    int cell;
    int cells;
    int type;
    Vec3 position;
    int pad24;
    float size;
    Range *range;
    void *config;
} SpawnArgs;

extern Transform D_002F3D68;

extern void func_0EABF0(Vec3 *out, Transform *m, Vec3 *in);
extern void func_0EB120(Vec3 *a, Vec3 *b, Vec3 *c, float x, float y, float z);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);
extern void func_0ECD00(Transform *out, void *unused, Transform *in, float x, float y, float z);
extern void func_0F8718(SpawnArgs *args);

static __inline__ float NextRandom(float seed)
{
    float high = (float)(int)(seed * 7.826379e-06f);

    return __builtin_fabsf((seed - high * 127773.0f) * 16807.0f - high * 2836.0f);
}

static __inline__ void Set3(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Rotate(Transform *out, float x, float y, float z)
{
    func_0EB120(&out->axis[0], &out->axis[1], &out->axis[2], x, y, z);
    Set3(&out->pos, 0.0f, 0.0f, 0.0f);
}

static __inline__ void Translate(Transform *t, Vec3 *offset)
{
    float x = offset->x;
    float y = offset->y;
    float z = offset->z;

    t->pos.x += x;
    t->pos.y += y;
    t->pos.z += z;
}

static __inline__ void Scale(Transform *out, Transform *in, Vec3 *scale)
{
    func_0ECD00(out, 0, in, scale->x, scale->y, scale->z);
}

static __inline__ void Multiply(Transform *out, Transform *a, Transform *b)
{
    func_0EC3A0(out, a, b);
}

static __inline__ void CellPosition(Vec3 *out, int cell, int columns, int rows)
{
    int row = cell / columns;
    int column = cell % columns;

    out->x = (float)column - (float)(columns - 1) * 0.5f;
    out->y = (float)row - (float)(rows - 1) * 0.5f;
    out->z = 0.0f;
}

int func_104CA8(Schedule *schedule, Launcher *launcher, Vec3 *normal, Vec3 *center, Vec3 *extent, Transform *m, void *owner)
{
    Transform turn;
    Transform transform;
    SpawnArgs args;
    Vec3 cellPosition;
    Vec3 offset;
    Vec3 point;
    Vec3 target;
    Path path;
    Range range;
    Transform *parent;
    float minX;
    float rangeX;
    float minY;
    float rangeY;
    float minZ;
    float rangeZ;
    float minInterval;
    float rangeInterval;
    float minSize;
    float rangeSize;
    float targetX;
    float targetY;
    float targetZ;
    float targetRangeX;
    float targetRangeY;
    float targetRangeZ;
    float seed;
    int columns;
    int rows;
    int cells;
    int cycle;

    if (schedule->count == schedule->limit) {
        return 0;
    }
    schedule->timer -= 1.0f;
    if (schedule->timer > 0.0f) {
        return 1;
    }
    minX = launcher->min.offset.x;
    rangeX = (launcher->max.offset.x - minX) * 4.6566129e-10f;
    minY = launcher->min.offset.y;
    rangeY = (launcher->max.offset.y - minY) * 4.6566129e-10f;
    minZ = launcher->min.offset.z;
    rangeZ = (launcher->max.offset.z - minZ) * 4.6566129e-10f;
    minInterval = launcher->min.interval;
    rangeInterval = (launcher->max.interval - minInterval) * 4.6566129e-10f;
    minSize = launcher->min.size;
    rangeSize = (launcher->max.size - minSize) * 4.6566129e-10f;
    targetX = center->x - extent->x;
    targetRangeX = extent->x * 9.3132257e-10f;
    targetY = center->y - extent->y;
    targetRangeY = extent->y * 9.3132257e-10f;
    targetZ = center->z - extent->z;
    targetRangeZ = extent->z * 9.3132257e-10f;
    parent = &D_002F3D68;
    Rotate(&turn, launcher->rotation.x, launcher->rotation.y, launcher->rotation.z);
    Scale(&transform, &turn, &launcher->scale);
    Translate(&transform, &launcher->position);
    Multiply(&transform, &transform, parent);
    columns = launcher->grid->columns;
    rows = launcher->grid->rows;
    cells = columns * rows;
    seed = rand();
    cycle = cells;
    for (;;) {
        int cell = schedule->count % cycle;
        float sizeSeed;
        float ySeed;
        float zSeed;
        float intervalSeed;
        float xSeed;
        float size;
        float interval;

        CellPosition(&cellPosition, cell, columns, rows);
        offset.x = minX + rangeX * seed;
        ySeed = NextRandom(seed);
        offset.y = minY + rangeY * ySeed;
        zSeed = NextRandom(ySeed);
        offset.z = minZ + rangeZ * zSeed;
        intervalSeed = NextRandom(zSeed);
        interval = (minInterval + rangeInterval * intervalSeed + launcher->interval) * launcher->intervalScale;
        sizeSeed = NextRandom(intervalSeed);
        size = (launcher->size + (minSize + rangeSize * sizeSeed)) * launcher->sizeScale;
        xSeed = NextRandom(sizeSeed);
        point.x = targetX + targetRangeX * xSeed;
        ySeed = NextRandom(xSeed);
        point.y = targetY + targetRangeY * ySeed;
        zSeed = NextRandom(ySeed);
        point.z = targetZ + targetRangeZ * zSeed;
        seed = zSeed;
        func_0EABF0(&target, m, &point);
        path.kind = 0;
        path.target = target;
        path.normal = *normal;
        range = *launcher->range;
        range.path = &path;
        args.launcher = launcher;
        args.owner = owner;
        args.slot = -1;
        args.cell = cell;
        args.cells = cells;
        args.type = launcher->type;
        args.pad24 = 0;
        args.size = size;
        args.range = &range;
        args.config = launcher->config;
        Set3(&args.position, cellPosition.x + offset.x, cellPosition.y + offset.y, cellPosition.z + offset.z);
        func_0EABF0(&args.position, &transform, &args.position);
        func_0F8718(&args);
        if (++schedule->count == schedule->limit) {
            break;
        }
        schedule->timer += interval;
        if (schedule->timer > 0.0f) {
            return 1;
        }
    }
    return 1;
}
