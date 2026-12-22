/* RAC5 role
 * Symbol: func_018018
 * Name: InsertStaticObjectsInGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers all objects of the two static object lists of the
 *   world in the collision grids. For each object of an active group it sets
 *   up the grid entry stored inside the object (kind 3 or 4, owner, empty
 *   index), gets the bounds and, when the object is not wider than the largest
 *   cell size D_001D9094, inserts the entry in the small grid (up to 8 units)
 *   or in the large one. Does nothing when func_0133C0 returns 0.
 * Evidence: D_001D9094 is the cell size stored by the accepted grid setup
 *   LEVEL_01_0130F0, which also builds the two grids D_00216E78 and allocates
 *   one candidate per object of the same world counters; func_080CF8 and
 *   func_080488 fill two corners. That kinds 3 and 4 are the two list types is
 *   seen from the code, their names are not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x018018; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x018018 */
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

extern World *D_001F0890;
extern Grid D_00216E78[2];
extern float D_001D9094;

extern int func_0133C0(void);
extern int func_080CF8(Vec3 *low, Vec3 *high, void *object);
extern int func_080488(Vec3 *low, Vec3 *high, void *object);
extern void func_0919C8(Grid *grid, GridEntry *entry, Vec3 *low, Vec3 *high, unsigned int flags);

static inline int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(GridEntry *entry, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    entry->grid = grid;
    func_0919C8(&D_00216E78[grid], entry, low, high, flags);
}

void func_018018(void)
{
    Vec3 low;
    Vec3 high3;
    Vec3 high4;

    if (!func_0133C0())
        return;
    {
        ObjectGroup *group = D_001F0890->groups_24;
        ObjectGroup *end = group + D_001F0890->count_28;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x54);

                entry->kind = 3;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_080CF8(&low, &high3, object)) {
                    float dx = high3.x - low.x;
                    float dz = high3.z - low.z;

                    if (!(dx > D_001D9094) && !(dz > D_001D9094)) {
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
        ObjectGroup *group = D_001F0890->groups_14;
        ObjectGroup *end = group + D_001F0890->count_18;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x48);

                entry->kind = 4;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_080488(&low, &high4, object)) {
                    float dx = high4.x - low.x;
                    float dz = high4.z - low.z;

                    if (!(dx > D_001D9094) && !(dz > D_001D9094)) {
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
