/* RAC5 role
 * Symbol: func_197B00
 * Name: ActivateClover
 * Kind: descriptive
 * Subsystem: Objects / Lvl07Clover
 * Confidence: high
 * Behavior: Activates a clover. It turns two stored offsets into object
 *   addresses and returns 0 when one is missing; the pool entry of the linked
 *   object is given back with func_086728. It copies the matrix of the linked
 *   object, sets a byte to 0x14 and a flag, moves the linked object to 16.5
 *   units along the up axis from the anchor object and copies its matrix
 *   again. Then it clears its work record, sets up the bounds node and
 *   registers its bounds. It returns 1.
 * Evidence: It is the activate callback of the original class Lvl07Clover.
 *   Offsets are relative to D_0021B094; func_083F28 computes the bounds and
 *   func_0973F8 adds them to an entry of D_00244FF8. The meaning of the byte
 *   at 0x76 is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x197B00; one complete USA placement
 */

/* LEVEL_07.REL:0x197B00 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 dir;
    Vec4 pos;
} Mat4;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Obj *object_10;
    struct Node *back_14;
} Node;

typedef struct {
    Node node_00;
    char pad_18[0x14];
} Clover;

typedef struct {
    Obj *linked_00;
    Obj *anchor_04;
} Links;

struct Obj {
    Mat4 mat_00;
    char pad_40[0x14];
    Links *links_54;
    Clover *clover_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
};

typedef struct {
    char pad_00[0x68];
} Region;

extern int D_0021B094;
extern Region D_00244FF8[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_083F28(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_086728(Obj *o);
extern void func_0973F8(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ int ResolveRequired(Obj **link)
{
    int offset = (int)*link;

    if (offset == 0) {
        return 0;
    }
    *link = (Obj *)(D_0021B094 + offset);
    return 1;
}

static __inline__ void CopyMat(Mat4 *out, Mat4 *m)
{
    out->dir.x = m->dir.x;
    out->dir.y = m->dir.y;
    out->dir.z = m->dir.z;
    out->dir.w = m->dir.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *a, Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void UpdateBounds(Node *node, Obj *o, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_083F28(&lo, &hi, o)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        node->region_0F = region;
        func_0973F8(&D_00244FF8[region], node, &lo, &hi, flags);
    }
}

int func_197B00(Obj *o)
{
    Links *links = o->links_54;
    Clover *clover = o->clover_58;
    Obj *linked;
    Obj *anchor;

    if (!ResolveRequired(&links->linked_00)) {
        return 0;
    }
    func_086728(links->linked_00);
    if (!ResolveRequired(&links->anchor_04)) {
        return 0;
    }
    CopyMat(&o->mat_00, &links->linked_00->mat_00);
    o->b_76 = 0x14;
    o->flags_64 |= 0x20;
    linked = links->linked_00;
    anchor = links->anchor_04;
    AddScaled(&linked->mat_00.pos, &anchor->mat_00.pos, &anchor->mat_00.up, 16.5f);
    CopyMat(&o->mat_00, &linked->mat_00);
    memset(clover, 0, 0x2C);
    clover->node_00.object_10 = o;
    clover->node_00.kind_0E = 2;
    clover->node_00.back_14 = 0;
    clover->node_00.next_00 = 0;
    UpdateBounds(&clover->node_00, o, 0x681);
    return 1;
}
