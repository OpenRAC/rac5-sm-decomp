/* RAC5 role
 * Symbol: func_019598
 * Name: InsertStaticObjectsInGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers all objects of the two static object lists of the
 *   world in the collision grids. For each object of an active group it sets
 *   up the grid entry stored inside the object (kind 3 or 4, owner, empty
 *   index), gets the bounds and, when the object is not wider than the largest
 *   cell size D_00237E14, inserts the entry in the small grid (up to 8 units)
 *   or in the large one. Does nothing when func_013428 returns 0.
 * Evidence: D_00237E14 is the cell size stored by the accepted grid setup
 *   LEVEL_01_0130F0, which also builds the two grids D_0027E978 and allocates
 *   one candidate per object of the same world counters; func_08C390 and
 *   func_08BB20 fill two corners. That kinds 3 and 4 are the two list types is
 *   seen from the code, their names are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x019598; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x019598 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x68];
} Grid;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char grid;
    void *owner;
} GridEntry;

typedef struct {
    char pad_00[8];
    int active;
    char pad_0C[4];
    unsigned char *objects;
    unsigned int count;
} ObjectGroup;

typedef struct {
    char pad_00[0x14];
    ObjectGroup *groups_14;
    unsigned int count_18;
    char pad_1C[8];
    ObjectGroup *groups_24;
    unsigned int count_28;
} World;

extern World *D_0024FC50;
extern Grid D_0027E978[2];
extern float D_00237E14;

extern int func_013428(void);
extern int func_08C390(Vec3 *low, Vec3 *high, void *object);
extern int func_08BB20(Vec3 *low, Vec3 *high, void *object);
extern void func_09D190(Grid *grid, GridEntry *entry, Vec3 *low, Vec3 *high, unsigned int flags);

static inline int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(GridEntry *entry, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    entry->grid = grid;
    func_09D190(&D_0027E978[grid], entry, low, high, flags);
}

void func_019598(void)
{
    Vec3 low;
    Vec3 high3;
    Vec3 high4;

    if (!func_013428())
        return;
    {
        ObjectGroup *group = D_0024FC50->groups_24;
        ObjectGroup *end = group + D_0024FC50->count_28;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x54);

                entry->kind = 3;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_08C390(&low, &high3, object)) {
                    float dx = high3.x - low.x;
                    float dz = high3.z - low.z;

                    if (!(dx > D_00237E14) && !(dz > D_00237E14)) {
                        int grid = IsLarge(dx, dz);
                        unsigned int flags = 2;

                        flags |= 0x4200;
                        flags |= (~object[0x61] & 1) << 5;
                        Insert(entry, grid, &low, &high3, flags);
                    }
                }
                object += 0x64 + object[0x62] * 8;
            }
        }
    }
    {
        ObjectGroup *group = D_0024FC50->groups_14;
        ObjectGroup *end = group + D_0024FC50->count_18;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x48);

                entry->kind = 4;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_08BB20(&low, &high4, object)) {
                    float dx = high4.x - low.x;
                    float dz = high4.z - low.z;

                    if (!(dx > D_00237E14) && !(dz > D_00237E14)) {
                        int grid = IsLarge(dx, dz);
                        unsigned int flags = 4;

                        flags |= 0x4200;
                        flags |= (~object[0x53] & 1) << 5;
                        Insert(entry, grid, &low, &high4, flags);
                    }
                }
                object += 0x54 + object[0x51] * 8;
            }
        }
    }
}
