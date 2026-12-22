/* RAC5 role
 * Symbol: func_014FF8
 * Name: InsertStaticObjectsInGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers all objects of the two static object lists of the
 *   world in the collision grids. For each object of an active group it sets
 *   up the grid entry stored inside the object (kind 3 or 4, owner, empty
 *   index), gets the bounds and, when the object is not wider than the largest
 *   cell size D_000FD404, inserts the entry in the small grid (up to 8 units)
 *   or in the large one. Does nothing when func_0127E0 returns 0.
 * Evidence: D_000FD404 is the cell size stored by the accepted grid setup
 *   LEVEL_01_0130F0, which also builds the two grids D_00135D78 and allocates
 *   one candidate per object of the same world counters; func_064390 and
 *   func_063B70 fill two corners. That kinds 3 and 4 are the two list types is
 *   seen from the code, their names are not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x014FF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x014FF8 */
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

extern World *D_00116F80;
extern Grid D_00135D78[2];
extern float D_000FD404;

extern int func_0127E0(void);
extern int func_064390(Vec3 *low, Vec3 *high, void *object);
extern int func_063B70(Vec3 *low, Vec3 *high, void *object);
extern void func_073690(Grid *grid, GridEntry *entry, Vec3 *low, Vec3 *high, unsigned int flags);

static inline int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(GridEntry *entry, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    entry->grid = grid;
    func_073690(&D_00135D78[grid], entry, low, high, flags);
}

void func_014FF8(void)
{
    Vec3 low;
    Vec3 high3;
    Vec3 high4;

    if (!func_0127E0())
        return;
    {
        ObjectGroup *group = D_00116F80->groups_24;
        ObjectGroup *end = group + D_00116F80->count_28;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x54);

                entry->kind = 3;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_064390(&low, &high3, object)) {
                    float dx = high3.x - low.x;
                    float dz = high3.z - low.z;

                    if (!(dx > D_000FD404) && !(dz > D_000FD404)) {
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
        ObjectGroup *group = D_00116F80->groups_14;
        ObjectGroup *end = group + D_00116F80->count_18;

        for (; group < end; group++) {
            unsigned char *object = group->objects;
            unsigned int i;

            for (i = 0; i < group->count; i++) {
                GridEntry *entry = (GridEntry *)(object + 0x48);

                entry->kind = 4;
                entry->owner = object;
                entry->index = 0xFFFF;
                if (group->active && func_063B70(&low, &high4, object)) {
                    float dx = high4.x - low.x;
                    float dz = high4.z - low.z;

                    if (!(dx > D_000FD404) && !(dz > D_000FD404)) {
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
