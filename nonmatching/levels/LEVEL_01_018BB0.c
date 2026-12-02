/* LEVEL_01.REL:0x018BB0 initializes and inserts two sets of dynamic grid entries. */
typedef struct {
    char padding_00[0x68];
} Grid;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char grid;
    void *owner;
} GridEntry;

typedef struct {
    char padding_00[8];
    int active;
    char padding_0c[4];
    unsigned char *objects;
    unsigned int count;
} ObjectGroup;

typedef struct {
    char padding_00[0x14];
    ObjectGroup *groups_14;
    unsigned int count_18;
    char padding_1c[8];
    ObjectGroup *groups_24;
    unsigned int count_28;
} World;

extern World *D_00206D90;
extern Grid D_0022F6F8[2];
extern float D_001EF294;
extern int func_0133C0(void);
extern int func_084318(float *, float *, void *);
extern int func_083A50(float *, float *, void *);
extern void func_095270(Grid *, GridEntry *, float *, float *, unsigned int);

static inline void insert(GridEntry *entry, const unsigned char *object, int flag_offset,
                          float *low, float *high, unsigned int mask)
{
    float width = high[0] - low[0];
    float depth = high[2] - low[2];

    if (!(D_001EF294 < width) && !(D_001EF294 < depth)) {
        int grid = 8.0f < width || 8.0f < depth;
        unsigned int flags = ((~object[flag_offset] & 1) << 5) | mask;

        entry->grid = grid;
        func_095270(&D_0022F6F8[grid], entry, low, high, flags);
    }
}

void func_018BB0(void)
{
    ObjectGroup *group, *end;
    unsigned int i;
    unsigned char *object;
    float low[3], high_kind3[3], high_kind4[3];

    if (!func_0133C0())
        return;
    group = D_00206D90->groups_24;
    end = group + D_00206D90->count_28;
    for (; group < end; group++) {
        object = group->objects;
        for (i = 0; i < group->count; i++) {
            GridEntry *entry = (GridEntry *)(object + 0x54);

            entry->kind = 3;
            entry->owner = object;
            entry->index = 0xffff;
            if (group->active && func_084318(low, high_kind3, object))
                insert(entry, object, 0x61, low, high_kind3, 0x4202);
            object += 0x64 + object[0x62] * 8;
        }
    }
    group = D_00206D90->groups_14;
    end = group + D_00206D90->count_18;
    for (; group < end; group++) {
        object = group->objects;
        for (i = 0; i < group->count; i++) {
            GridEntry *entry = (GridEntry *)(object + 0x48);

            entry->kind = 4;
            entry->owner = object;
            entry->index = 0xffff;
            if (group->active && func_083A50(low, high_kind4, object))
                insert(entry, object, 0x53, low, high_kind4, 0x4204);
            object += 0x54 + object[0x51] * 8;
        }
    }
}

/* USA REL, pinned -O2 -G0. 20 isolated placements.
 * Representative body 764/760 bytes, 143 differing words, first difference +0x34.
 * Remaining work
 * Establish the distinct helper bindings and the result and stack layouts for both entry paths.
 */
