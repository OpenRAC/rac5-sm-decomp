/* RAC5 role
 * Symbol: func_1DB238
 * Name: FindObjectOneStepBelow
 * Kind: descriptive
 * Subsystem: Objects / Stacked crates
 * Confidence: medium
 * Behavior: Computes the position one fixed step away from the object and
 *   gathers the objects in a box that reaches 1.01 units below it. It returns
 *   the first object of one of five listed kinds that is in state 1, lies
 *   lower than the given object and stands within 0.01 of the computed
 *   position on every axis, or 0 when there is none.
 * Evidence: func_0956D0 gathers list entries of the two regions at
 *   D_0024A578, D_00244EC0 holds the five kind identifiers and D_00230D88 the
 *   step vector. The accepted caller at 0x1DB8E8 uses the result when a
 *   falling object of the same family comes to rest. The names of the kinds
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1DB238; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1DB238 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Box {
    Vec4 lo;
    Vec4 hi;
} Box;

typedef struct Flag {
    unsigned char value;
} Flag;

typedef struct Kind {
    char pad00[0x24];
    int id;
} Kind;

typedef struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Kind *kind;
    char pad44[0x20];
    unsigned int flags;
} Obj;

typedef struct Node {
    int pad00;
    Obj *obj;
} Node;

typedef struct Region {
    char pad00[0x68];
} Region;

extern Vec3 D_00230D88;
extern Region D_0024A578[2];
extern Node **D_0024A648;
extern int D_00244EC0[5];

extern float fabsf(float x);
extern int func_0956D0(Node **list, Region *region, Vec3 *lo, Vec3 *hi, int a, int b);

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Below(Vec3 *out, Vec3 *a, float depth)
{
    float z = a->z;
    float y = a->y - depth;
    out->x = a->x;
    out->z = z;
    out->y = y;
}

static inline Flag IsNear(float a, float b, float eps)
{
    Flag near;

    near.value = fabsf(a - b) <= eps;
    return near;
}

static inline Flag SamePoint(Vec3 *a, Vec3 *b, float eps)
{
    Flag same;

    same.value = 0;
    if (IsNear(a->x, b->x, eps).value && IsNear(a->y, b->y, eps).value && IsNear(a->z, b->z, eps).value)
        same.value = 1;
    return same;
}

static inline Node **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Node **list = D_0024A648;
    Region *region = D_0024A578;

    do {
        list += func_0956D0(list, region, lo, hi, a, b);
        region++;
    } while (region < D_0024A578 + 2);
    return list;
}

Obj *func_1DB238(Obj *obj)
{
    Vec3 expected;
    Box box;
    Vec3 *lo;
    Node **list;
    Node **p;
    Node **end;
    unsigned int k;
    int count;

    Sub(&expected, &obj->pos, &D_00230D88);
    Below((Vec3 *)&box.lo, &obj->pos, 1.01f);
    lo = (Vec3 *)&box.lo;
    list = Gather(lo, &obj->pos, 0x29, 1);
    count = list - D_0024A648;
    p = D_0024A648;
    end = p + count;
    for (; p != end; p++) {
        Obj *other = (*p)->obj;

        for (k = 0; k < 5; k++) {
            if (other->kind != 0 && other->kind->id == D_00244EC0[k]) {
                if ((other->flags & 7) == 1 && other->pos.y < obj->pos.y && SamePoint(&expected, &other->pos, 0.01f).value)
                    return other;
                break;
            }
        }
    }
    return 0;
}
