/* USA LEVEL_04.REL:0x19CBC8. Retained C candidate.
 * pinned/gnu-ee-trial -O2 -G0. 268/288 bytes, 67 differing words, first at
 * +0x10 at each of 2 isolated placements. Recover the two conditional
 * rereads of the collision entry and reconcile item versus pointer typing
 * with the accepted callers.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} CollisionEntry;

typedef struct {
    char pad00[0x64];
    CollisionEntry *entries;
} CollisionTable;

typedef struct {
    char pad00[8];
    unsigned short entry;
    char pad0A;
    unsigned char table;
} ItemCollision;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0xA];
    unsigned char hidden;
    char pad47[0x11];
    ItemCollision *collision;
} Item;

extern CollisionTable D_00249EF8[];
extern Item *func_01BEB0(Vec3 *pos, int kind, int flags, int mask, int filter, float radius);

int func_19CBC8(int item_address)
{
    Item *item = (Item *)item_address;
    ItemCollision *collision;
    Vec3 probe;
    int found;

    if (item->hidden == 1)
        return 0;

    probe.x = item->pos.x;
    probe.y = item->pos.y;
    probe.y += 0.47f;
    probe.z = item->pos.z;
    collision = item->collision;

    if (collision->entry != 0xFFFF) {
        CollisionEntry *entry = &D_00249EF8[collision->table].entries[collision->entry];
        entry->flags |= 8;
    }

    found = func_01BEB0(&probe, 0xA9, 0x81, 0xFFFF, 0, 0.27f) != 0;

    if (collision->entry != 0xFFFF) {
        CollisionEntry *entry = &D_00249EF8[collision->table].entries[collision->entry];
        entry->flags &= 0xFFF7;
    }

    return !found;
}
