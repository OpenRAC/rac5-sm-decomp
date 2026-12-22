/* RAC5 role
 * Symbol: func_179350
 * Name: ResetCrateBounds
 * Kind: descriptive
 * Subsystem: Multiplayer / Crates
 * Confidence: high
 * Behavior: Does nothing unless the global D_002D6E89 is set. It sets the
 *   two ids of the table to -1, releases the node list of the table with
 *   func_179B18, resets the crate fields with func_177D70, and computes the
 *   crate box from its three axes and position, with the center half a unit
 *   below the position along the up axis. It clears the state byte of the
 *   collision record and registers the box in the pool D_001CF6F8 with flags
 *   0x181.
 * Evidence: func_0FAF60 turns the size vector D_001CA758 and the three axes
 *   into an extent, and func_086898 receives the pool, the record, the lower
 *   corner and the upper corner. The meaning of the flag bits 0x181 is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x179350; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x179350 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) Vec4;

typedef struct Table {
    unsigned char pad00[0x38];
    int ids[2];
    unsigned char pad40[4];
    void *list;
} Table;

typedef struct Proxy {
    unsigned char pad00[3];
    unsigned char state;
} Proxy;

typedef struct Item {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    unsigned char pad40[0x18];
    Proxy *proxy;
} Item;

extern unsigned char D_002D6E89;
extern Vec4 D_001CA758;
extern unsigned char D_001CF6F8[];
extern void func_179B18(Table *table);
extern void func_177D70(char *object);
extern void func_0FAF60(Vec4 *out, const Vec4 *extent, const Vec4 *first, const Vec4 *second, const Vec4 *third);
extern void func_086898(void *pool, Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ void AddScaled(Vec4 *out, const Vec4 *base, const Vec4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Register(Item *item, Vec4 *lo, Vec4 *hi)
{
    Proxy *proxy = item->proxy;

    proxy->state = 0;
    func_086898(D_001CF6F8, proxy, lo, hi, 0x181);
}

void func_179350(Table *table, Item *item)
{
    Vec4 lo;
    Vec4 hi;
    Vec4 extent;
    Vec4 center;
    unsigned int i;

    if (!D_002D6E89)
        return;
    for (i = 0; i < 2; ++i)
        table->ids[i] = -1;
    func_179B18(table);
    func_177D70((char *)item);
    func_0FAF60(&extent, &D_001CA758, &item->right, &item->up, &item->forward);
    AddScaled(&center, &item->pos, &item->up, -0.5f);
    Sub(&lo, &center, &extent);
    Add(&hi, &center, &extent);
    Register(item, &lo, &hi);
}
