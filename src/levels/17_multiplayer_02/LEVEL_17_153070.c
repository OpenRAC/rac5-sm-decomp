/* RAC5 role
 * Symbol: func_153070
 * Name: SetupLevelMP02Textures
 * Kind: descriptive
 * Subsystem: Multiplayer / Level setup
 * Confidence: medium
 * Behavior: Searches the texture table of the level four times by a fixed
 *   hash. For each entry found it stores the start address of its data and the
 *   end address, which is the start plus the block count times 128, in a pair
 *   of globals. There is no guard for a missing entry.
 * Evidence: The class callback is LevelMP02Controller::level_setup; the
 *   table is the entry list at offset 0x34 with its count at 0x38 of the
 *   record behind D_001A7EA0. The hashes are not resolved to names, and that
 *   the entries are textures is inferred from the 128-byte block size.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x153070; one complete USA placement
 */

/* LEVEL_17.REL:0x153070 */
typedef struct Texture {
    char pad_00[0xC];
    int start;
    char pad_10[0x24 - 0x10];
    unsigned int id;
    char pad_28[0x30 - 0x28];
    int count;
    char pad_34[0x44 - 0x34];
} Texture;

typedef struct Table {
    char pad_00[0x34];
    Texture *entries;
    unsigned int count;
} Table;

extern Table *D_001A7EA0;
extern int D_001B11F4[1];
extern int D_001B11F8[1];
extern int D_001B11FC[1];
extern int D_001B1200[1];
extern int D_001B1204[1];
extern int D_001B1208[1];
extern int D_001B120C[1];
extern int D_001B1210[1];

static __inline__ Texture *Find(unsigned int id)
{
    Table *t = D_001A7EA0;
    unsigned int i;

    for (i = 0; i < t->count; i++) {
        Texture *e = &t->entries[i];

        if (e->id == id)
            return e;
    }
    return 0;
}

void func_153070(void)
{
    Texture *first;
    Texture *second;
    Texture *third;
    Texture *fourth;

    first = Find(0x0EC2F48F);
    D_001B11F4[0] = first->start;
    D_001B11F8[0] = D_001B11F4[0] + (first->count << 7);
    second = Find(0xC9B607EE);
    D_001B11FC[0] = second->start;
    D_001B1200[0] = D_001B11FC[0] + (second->count << 7);
    third = Find(0x9F6FE64B);
    D_001B1204[0] = third->start;
    D_001B1208[0] = D_001B1204[0] + (third->count << 7);
    fourth = Find(0x50C45F32);
    D_001B120C[0] = fourth->start;
    D_001B1210[0] = D_001B120C[0] + (fourth->count << 7);
}
