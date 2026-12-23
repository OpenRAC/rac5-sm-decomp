/* RAC5 role
 * Symbol: func_130FF0
 * Name: BuildGiantClankVisibility
 * Kind: descriptive
 * Subsystem: Giant Clank / World
 * Confidence: high
 * Behavior: Builds the visibility data of the giant clank world. It walks a
 *   cursor along the flight path in sections of 500 units, samples the path
 *   every 100 units inside each section, and tests every object of every
 *   sector against the view distance and the direction of flight. For each
 *   section it stores the sectors that hold visible objects with their object
 *   lists, then fills a table that gives the section of each path segment.
 *   Returns nothing.
 * Evidence: The allocation file name is MOBYS/GC/GCS_World.cpp. func_12FDF8,
 *   func_12FE08 and func_1300B8 reset, advance and sample a cursor on the path
 *   at D_002A8B5C, D_0015DF9C is the view distance and the results go to the
 *   world object D_002F3D20. The names of the sectors and objects are inferred
 *   from the way they are walked.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x130FF0, LEVEL_21.REL + 0x130FF0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x130FF0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x34];
    Vec3 offset;
    float radius;
    char pad44[0x1C];
    Vec3 position;
    char pad6C[4];
} Object;

typedef struct {
    char pad00[4];
    Object *objects;
    int count;
    char pad0C[0xB0];
} Sector;

typedef struct {
    Sector *sector;
    Object **objects;
    int count;
} SectorList;

typedef struct {
    SectorList *lists;
    int listCount;
    Object **objects;
    int objectCount;
    int start;
} Section;

typedef struct {
    char pad00[0xEC];
    Sector *sectors;
    int sectorCount;
    char padF4[0xA4];
    Section *sections;
    int sectionCount;
    unsigned char *sectionMap;
} World;

typedef struct {
    void *segments;
    int count;
    float length;
} Path;

typedef struct {
    int index;
    float position;
} Walker;

extern "C" {
extern float D_0015DF9C;
extern char D_00171590[];
extern Path D_002A8B5C;
extern World D_002F3D20;

extern float ceilf(float x);
extern float sqrtf(float x);
extern void *func_0D4FE0(int size, int type, char *file, int line);
extern void func_12FDF8(Walker *walker, int index);
extern void func_12FE08(Walker *walker, Path *path, float distance, int loop, int callbacks);
extern void func_1300B8(Vec3 *position, Vec3 *direction, Vec3 *up, Path *path, Walker *walker);
void func_130FF0(void);
}

inline bool IsBefore(const Walker *walker, const Walker *end)
{
    return walker->index < end->index;
}

inline float Sqrt(float x)
{
    return sqrtf(x);
}

inline bool IsVisible(const Object *object, const Vec3 *position, const Vec3 *direction, float margin)
{
    float x = object->position.x - position->x;
    float y = object->position.y - position->y;
    float z = object->position.z - position->z;
    float centerX = x + object->offset.x;
    float centerY = y + object->offset.y;
    float centerZ = z + object->offset.z;
    float squared = x * x + y * y + z * z;
    float radius = object->radius + margin;
    float front = centerX * direction->x + centerY * direction->y + centerZ * direction->z + radius;
    float distance = Sqrt(squared);

    return distance - radius < D_0015DF9C && front > 0.0f;
}

void func_130FF0(void)
{
    Path *path = &D_002A8B5C;
    int segments = path->count;
    Section *sections;
    Section *section;
    int last;
    Walker walker;
    unsigned char *map;
    int count;
    int entry;
    int segment;

    last = segments - 2;
    sections = (Section *)func_0D4FE0((int)ceilf(path->length / 500.0f) * sizeof(Section), 0, D_00171590, 185);
    section = sections;
    func_12FDF8(&walker, 0);
    do {
        int start = walker.index;
        int listCount;
        int objectCount;
        int sectorCount;
        int i;
        Walker step;
        Vec3 position;
        Vec3 direction;
        Vec3 up;

        func_12FE08(&walker, path, walker.position + 500.0f, 0, 0);
        if (walker.position > 0.0f && walker.index < last) {
            walker.index++;
            walker.position = 0.0f;
        }
        listCount = 0;
        objectCount = 0;
        sectorCount = D_002F3D20.sectorCount;
        for (i = 0; i != sectorCount; i++) {
            Sector *sector = &D_002F3D20.sectors[i];
            int hits = 0;
            int objects = sector->count;
            int j;

            for (j = 0; j != objects; j++) {
                Object *object = &sector->objects[j];
                bool end;

                step.index = start;
                step.position = 0.0f;
                for (;;) {
                    end = false;
                    func_12FE08(&step, path, 100.0f, 0, 0);
                    if (!IsBefore(&step, &walker)) {
                        func_1300B8(&position, &direction, &up, path, &walker);
                        end = true;
                    } else {
                        func_1300B8(&position, &direction, &up, path, &step);
                    }
                    if (IsVisible(object, &position, &direction, 100.0f)) {
                        hits++;
                        break;
                    }
                    if (end)
                        break;
                }
            }
            if (hits) {
                objectCount += hits;
                listCount++;
            }
        }
        if (objectCount) {
            SectorList *lists = (SectorList *)func_0D4FE0(listCount * sizeof(SectorList), 0, D_00171590, 263);
            Object **visible = (Object **)func_0D4FE0(objectCount * sizeof(Object *), 0, D_00171590, 264);
            SectorList *list = lists;
            Object **next = visible;
            int k;
            Vec3 direction;
            Vec3 up;

            for (k = 0; k != sectorCount; k++) {
                Sector *sector = &D_002F3D20.sectors[k];
                int objects = sector->count;
                Object **first = next;
                int j;
                int hits;

                for (j = 0; j != objects; j++) {
                    Object *object = &sector->objects[j];
                    bool end;

                    step.index = start;
                    step.position = 0.0f;
                    for (;;) {
                        end = false;
                        func_12FE08(&step, path, 100.0f, 0, 0);
                        if (!IsBefore(&step, &walker)) {
                            func_1300B8(&position, &direction, &up, path, &walker);
                            end = true;
                        } else {
                            func_1300B8(&position, &direction, &up, path, &step);
                        }
                        if (IsVisible(object, &position, &direction, 100.0f)) {
                            *next++ = object;
                            break;
                        }
                        if (end)
                            break;
                    }
                }
                hits = next - first;
                if (hits) {
                    list->sector = sector;
                    list->objects = first;
                    list->count = hits;
                    list++;
                }
            }
            section->lists = lists;
            section->objects = visible;
        } else {
            section->lists = 0;
            section->objects = 0;
        }
        section->listCount = listCount;
        section->objectCount = objectCount;
        section->start = start;
        section++;
    } while (walker.index != last);
    count = section - sections;
    D_002F3D20.sections = sections;
    D_002F3D20.sectionCount = count;
    map = (unsigned char *)func_0D4FE0(segments, 0, D_00171590, 343);
    segment = 0;
    for (entry = 1; entry < count; entry++) {
        int end = sections[entry].start;

        for (; segment < end; segment++)
            map[segment] = entry - 1;
    }
    for (; segment < segments; segment++)
        map[segment] = count - 1;
    D_002F3D20.sectionMap = map;
}
