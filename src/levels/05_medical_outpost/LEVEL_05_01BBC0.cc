/* RAC5 role
 * Symbol: func_01BBC0
 * Name: CollectObjectsInRadiusSorted
 * Kind: descriptive
 * Subsystem: Collision / Object query
 * Confidence: high
 * Behavior: Collects the objects near a point. It gathers the registered
 *   proxies that touch the box around a sphere from two pools, keeps the
 *   owners whose class category is set in the bit mask and whose position lies
 *   inside the radius, and stores each one with its squared distance until the
 *   output array is full. It sorts the array by distance and returns the
 *   number of entries.
 * Evidence: func_093198 fills the list at D_0021B4C8 from the two pools at
 *   D_0021B3F8, and qsort runs with the accepted comparison func_01BB68 on the
 *   distance. The accepted LEVEL_01:0x01C818 walks the same list and returns
 *   only the nearest object; the same query in OpenRAC/rac-sac-decomp is named
 *   MOBYCOLL_FindNearestMobyWithSphere, and its last parameter, a collision
 *   category, is not read here either. The unused scoped object only keeps the
 *   4 bytes that the frame reserves.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x01BBC0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x01BBC0 */
typedef struct {
    char pad0[0x3F];
    unsigned char kind;
} Kind;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[0x4];
    Kind *kind;
} Node;

typedef struct {
    int pad;
    Node *node;
} Ref;

typedef struct {
    Node *node;
    float dist;
} Hit;

typedef struct {
    char pad0[0x68];
} Cell;

typedef struct {
    float lo[4];
    float hi[4];
} Box;

extern "C" {
extern Cell D_0021B3F8[2];
extern Ref **D_0021B4C8;

extern int func_093198(Ref **end, Cell *c, float *min, float *max, int a, int b);
extern void qsort(void *base, unsigned int n, unsigned int size, int (*cmp)(const void *, const void *));
extern int func_01BB68(const void *a, const void *b);

int func_01BBC0(Hit *out, int max, float *pos, int a, int b, int mask, int category, float radius);
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline bool IsSkipped(int mask, int kind)
{
    return !((mask >> kind) & 1);
}

static inline Ref **Gather(float *lo, float *hi, int a, int b)
{
    Ref **cur = D_0021B4C8;
    Cell *c = D_0021B3F8;

    do {
        cur += func_093198(cur, c, lo, hi, a, b);
        c++;
    } while (c < D_0021B3F8 + 2);
    return cur;
}

int func_01BBC0(Hit *out, int max, float *pos, int a, int b, int mask, int category, float radius)
{
    Box box;
    int count;
    Ref **cur;
    Ref **list;
    Ref **p;
    Ref **end;
    Node *node;
    float dx, dy, dz, d;
    float *np;
    int n = 0;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */

    box.lo[0] = pos[0] - radius;
    box.lo[1] = pos[1] - radius;
    box.lo[2] = pos[2] - radius;
    box.hi[0] = pos[0] + radius;
    box.hi[1] = pos[1] + radius;
    box.hi[2] = pos[2] + radius;
    cur = Gather(box.lo, box.hi, a, b);
    list = D_0021B4C8;
    count = cur - list;
    p = list;
    end = list + count;
    for (; p != end; p++) {
        node = (*p)->node;
        if (!IsSkipped(mask, node->kind->kind)) {
            np = node->pos;
            dx = np[0] - pos[0];
            dy = np[1] - pos[1];
            dz = np[2] - pos[2];
            d = dx * dx + dy * dy + dz * dz;
            if (d < radius * radius) {
                out[n].node = node;
                out[n].dist = d;
                n++;
                if (n == max) {
                    break;
                }
            }
        }
    }
    qsort(out, n, 8, func_01BB68);
    return n;
}
