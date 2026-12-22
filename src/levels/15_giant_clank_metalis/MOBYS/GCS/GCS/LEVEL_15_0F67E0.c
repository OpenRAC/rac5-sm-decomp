/* RAC5 role
 * Symbol: func_0F67E0
 * Name: InitUnitCostTable
 * Kind: descriptive
 * Subsystem: Giant Clank / Level start-up
 * Confidence: medium
 * Behavior: Adds up the four cost values of every object registered in the
 *   level manager, plus the extra ones counted by func_0FA730. For each of the
 *   four values it divides the budget of the level settings by the total, or
 *   uses the total itself where the budget is zero, and stores the four
 *   resulting scales. The eight base cost rows D_0016F288 are multiplied by
 *   these scales and the first column is divided by the first budget value,
 *   which is ten times larger when func_022148 is true. It then allocates a
 *   table with the running unit number at which every object starts, and at
 *   the end resets two status flags for the levels 15 and 21 when a progress
 *   bit is not set.
 * Evidence: The allocation goes through MEM_malloc with the file name
 *   MOBYS/GCS/GCS.cpp, and the function is called by the start-up function
 *   LEVEL_15:0x0F7BD0. func_0FA730 returns a count and that count times one
 *   row of the table that starts at D_002ECC04. What the four cost values
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F67E0, LEVEL_21.REL + 0x0F67E0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F67E0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Component Component;

struct Component {
    char pad00[0xC];
    int (*count)(Vec4 *cost, Component *self);
};

typedef struct Link {
    struct Link *next;
    int type;
    int f08;
    Component *component;
} Link;

typedef struct {
    char pad00[0x34];
    Link *links;
} Item;

typedef struct {
    Item *items;
    int count;
} ItemList;

typedef struct {
    char pad00[0x14];
    Vec4 budget;
} Settings;

typedef struct {
    int f00;
    ItemList list;
    char pad0C[0x44150];
    unsigned short *firstUnit;
    int listUnits;
    int totalUnits;
    int f44168;
    Settings *settings;
} Manager;

typedef struct {
    Vec4 costs[9];
    Vec4 scale;
} CostTable;

typedef struct {
    char pad00[9];
    unsigned char f09;
    unsigned char f0A;
    char pad0B[2];
    unsigned char f0D;
    unsigned char f0E;
} Flags;

extern Manager D_002A8B58;
extern CostTable D_002ECC04;
extern const Vec4 D_0016F288[8];
extern int D_0016EF70;
extern char D_0016F170[];
extern Flags D_001790B0;

extern int func_0FA730(Vec4 *cost);
extern int func_022148(void);
extern void *func_0D4FE0(int size, int zero, char *file, int line);
extern unsigned int func_0214A0(int index, unsigned int bit);

static inline void Add(Vec4 *d, const Vec4 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
    d->w += v->w;
}

static inline void Mul(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x * b->x;
    d->y = a->y * b->y;
    d->z = a->z * b->z;
    d->w = a->w * b->w;
}

static inline float Inverse(float v)
{
    return v <= 0.0f ? 0.0f : 1.0f / v;
}

void func_0F67E0(void)
{
    ItemList *list = &D_002A8B58.list;
    Item *items = list->items;
    int count = list->count;
    Item *item;
    Item *end;
    Item *entry;
    Item *last;
    Vec4 total;
    Vec4 cost;
    Vec4 budget;
    Vec4 inverse;
    float first;
    int units = 0;
    int extra;
    int listUnits;
    int i;
    Vec4 *costs;

    total.x = 0.0f;
    total.y = 0.0f;
    total.z = 0.0f;
    total.w = 0.0f;
    for (item = items, end = items + count; item != end; item++) {
        Link *link = item->links;

        while (link) {
            int type = link->type;

            if (type == 1)
                break;
            if (type == 0) {
                units += link->component->count(&cost, link->component);
                Add(&total, &cost);
                break;
            }
            link = link->next;
        }
    }
    extra = func_0FA730(&cost);
    Add(&total, &cost);
    first = D_002A8B58.settings->budget.x;
    if (func_022148())
        first *= 10.0f;
    budget = D_002A8B58.settings->budget;
    budget.x = first == 0.0f ? total.x : first;
    budget.y = D_002A8B58.settings->budget.y == 0.0f ? total.y : D_002A8B58.settings->budget.y;
    budget.z = D_002A8B58.settings->budget.z == 0.0f ? total.z : D_002A8B58.settings->budget.z;
    budget.w = D_002A8B58.settings->budget.w == 0.0f ? total.w : D_002A8B58.settings->budget.w;
    inverse.x = Inverse(total.x);
    inverse.y = Inverse(total.y);
    inverse.z = Inverse(total.z);
    inverse.w = Inverse(total.w);
    Mul(&D_002ECC04.scale, &budget, &inverse);
    costs = D_002ECC04.costs;
    for (i = 0; i < 8; i++) {
        Mul(&D_002ECC04.costs[i], &D_0016F288[i], &D_002ECC04.scale);
        costs[i].x /= first;
    }
    D_002A8B58.totalUnits = units + extra;
    D_002A8B58.firstUnit = func_0D4FE0(count * 2, 0, D_0016F170, 0x54C);
    listUnits = 0;
    for (entry = items, last = items + count; entry != last; entry++) {
        Link *link;
        Vec4 entryCost;

        D_002A8B58.firstUnit[entry - items] = listUnits;
        for (link = entry->links; link && link->type != 1; link = link->next) {
            if (link->type == 0) {
                listUnits += link->component->count(&entryCost, link->component);
                break;
            }
        }
    }
    D_002A8B58.listUnits = listUnits;
    if (D_0016EF70 == 15 && !func_0214A0(0x78, 5)) {
        D_001790B0.f0D = 1;
        D_001790B0.f09 = 0;
    } else if (D_0016EF70 == 21 && !func_0214A0(0x7A, 2)) {
        D_001790B0.f0E = 1;
        D_001790B0.f0A = 0;
    }
}
