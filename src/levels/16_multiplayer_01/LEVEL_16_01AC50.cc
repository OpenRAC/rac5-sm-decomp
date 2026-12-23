/* RAC5 role
 * Symbol: func_01AC50
 * Name: CollectObjectsOnRay
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: high
 * Behavior: Collects the objects that a ray of limited length meets. It
 *   gathers the registered proxies near the ray from two pools, keeps the
 *   owners whose class category is set in the bit mask, and tests each one
 *   against the shape list of the given slot of its current model or, when the
 *   slot is empty, against its mesh. Stores the objects that are hit until the
 *   output array is full and returns their number.
 * Evidence: func_086A90 fills the list at D_001DE4C8 from the two pools at
 *   D_001DE3F8, func_01E278 is the accepted test against a shape list and
 *   func_0F6BA8 the accepted segment test against a mesh. The accepted caller
 *   LEVEL_01:0x1C04B0 passes room for 10 objects, a start point, a unit
 *   direction and a length. The names of the two model slots and of the
 *   category bits are not known. The unused scoped object only keeps the 4
 *   bytes that the frame reserves.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x01AC50; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x01AC50 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Slot {
    unsigned char count;
    unsigned char pad_01[3];
    int shapes;
} Slot;

typedef struct Rec {
    char pad_00[0x0C];
    Slot *slot[2];
    int mesh;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct Desc {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x3F - 8];
    unsigned char bit;
} Desc;

typedef struct Item {
    char pad_00[0x40];
    Desc *desc;
    unsigned char index;
} Item;

typedef struct Entry {
    int w0;
    Item *item;
} Entry;

typedef struct Group {
    char pad[0x68];
} Group;

extern "C" {
extern Group D_001DE3F8[2];
extern Entry **D_001DE4C8;

extern int func_086A90(Entry **list, Group *group, const Vec3 *origin, const Vec3 *direction, float length, int filter_mask, int filter_value);
extern int func_0F6BA8(const Vec3 *origin, const Vec3 *direction, int mesh, float length, Item *item);
extern int func_01E278(const Vec3 *origin, const Vec3 *direction, int shapes, int count, float length, Item *item);

int func_01AC50(float length, Item **out, int max, const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, int categories,
                int slot);
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

int func_01AC50(float length, Item **out, int max, const Vec3 *origin, const Vec3 *direction, int filter_mask, int filter_value, int categories,
                int slot)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Entry **cur;
    Entry **list;
    Entry **end;
    Entry **p;
    Item **dst;
    unsigned int i;
    Item *item;
    Rec *rec;
    Slot *s;
    int count;
    int n;

    cur = D_001DE4C8;
    for (i = 0; i < 2; i++) {
        cur += func_086A90(cur, &D_001DE3F8[i], origin, direction, length, filter_mask, filter_value);
    }
    list = D_001DE4C8;
    n = cur - list;
    p = list;
    end = list + n;
    count = 0;
    if (p != end) {
        dst = out;
        do {
            item = (*p)->item;
            if (((categories >> item->desc->bit) ^ 1) & 1) {
                continue;
            }
            rec = &item->desc->recs[item->index];
            s = rec->slot[slot];
            if (s != 0) {
                if (func_01E278(origin, direction, s->shapes, s->count, length, item) == 0) {
                    continue;
                }
            } else {
                if (func_0F6BA8(origin, direction, rec->mesh, length, item) == 0) {
                    continue;
                }
            }
            *dst = item;
            count++;
            dst++;
            if (count == max) {
                return count;
            }
        } while (++p != end);
    }
    return count;
}
