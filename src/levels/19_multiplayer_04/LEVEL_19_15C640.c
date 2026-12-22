/* RAC5 role
 * Symbol: func_15C640
 * Name: ActivateTruck
 * Kind: descriptive
 * Subsystem: Objects / MP04Truck
 * Confidence: high
 * Behavior: Activates a truck. In game modes 1 and 2 of func_1135A8 it
 *   returns -1 at once. It turns two stored offsets into addresses and returns
 *   0 when one is missing. Then it sets up the bounds node and registers the
 *   bounds, copies the forward vector, puts the truck at the head of the list
 *   D_001BF01C, claims an effect slot, stores the start height and a random
 *   delay up to 60, starts the effect values and enters state 0. It returns 1.
 * Evidence: It is the activate callback of the original class MP04Truck.
 *   Offsets are relative to D_001B5A24, func_11E3B8 claims a slot by variant
 *   and number 4, func_11E2E8 sets its two values, func_0749E8 and func_086608
 *   compute and register the bounds. The meaning of the game mode numbers is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15C640; one complete USA placement
 */

/* LEVEL_19.REL:0x15C640 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int w_0C;
    int w_10;
    int w_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} ObjClass;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Obj *object_10;
    struct Node *back_14;
} Node;

typedef struct {
    int first_00;
    int second_04;
} Links;

typedef struct {
    Node node_00;
    Vec3 dir_18;
    Obj *next_24;
    int effect_28;
    int w_2C;
    float delay_30;
    float y_34;
    int w_38;
    unsigned char b_3C;
    unsigned char b_3D;
} Truck;

struct Obj {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[4];
    ObjClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    char pad_46[0xE];
    Links *links_54;
    Truck *truck_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Region;

extern int D_001B5A24;
extern Obj *D_001BF01C[1];
extern Region D_001DE578[];

extern int rand(void);
extern int func_0749E8(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_086608(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern unsigned int func_1135A8(void);
extern void func_11E2E8(float a, float b, int index);
extern int func_11E3B8(unsigned int a, unsigned int b);
extern void func_15D2A8(Obj *o, int state, int restart);

static __inline__ int ResolveRequired(int *link)
{
    int offset = *link;

    if (offset == 0) {
        return 0;
    }
    *link = D_001B5A24 + offset;
    return 1;
}

static __inline__ unsigned int GetFlags(Obj *o)
{
    ObjClass *c = o->class_40;
    Variant *v = &c->variants_04[o->variant_44];
    unsigned int flags = o->flags_64;
    unsigned int bits = (flags & 0x1420) | 1;

    if (v->w_0C != 0) {
        bits |= 0x80;
    }
    if (v->w_10 != 0) {
        bits |= 0x100;
    }
    if (v->w_14 != 0) {
        bits |= 0x200;
    }
    if (c->kind_3F == 1) {
        bits |= 0x800;
    }
    if ((flags >> 3) & 1) {
        bits |= 0x400;
    }
    return bits;
}

static __inline__ int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_0749E8(&lo, &hi, node->object_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        node->region_0F = region;
        func_086608(&D_001DE578[region], node, &lo, &hi, flags);
    }
}

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * 4.656613e-10f * limit;
}

int func_15C640(Obj *o)
{
    Links *links;
    Truck *truck;

    if (func_1135A8() - 1 < 2) {
        return -1;
    }
    links = o->links_54;
    if (!ResolveRequired(&links->first_00)) {
        return 0;
    }
    if (!ResolveRequired(&links->second_04)) {
        return 0;
    }
    truck = o->truck_58;
    truck->node_00.object_10 = o;
    truck->node_00.kind_0E = 2;
    truck->node_00.back_14 = 0;
    truck->node_00.next_00 = 0;
    UpdateBounds(&truck->node_00, GetFlags(o));
    CopyVec(&truck->dir_18, &o->dir_20);
    truck->next_24 = D_001BF01C[0];
    D_001BF01C[0] = o;
    truck->effect_28 = func_11E3B8(o->variant_44, 4);
    truck->w_2C = 0;
    truck->y_34 = o->pos_30.y;
    truck->delay_30 = RandomUpTo(60.0f);
    truck->b_3C = 0;
    truck->b_3D = 0;
    truck->w_38 = 0;
    func_11E2E8(0.0f, 3.0f, truck->effect_28);
    func_15D2A8(o, 0, 1);
    return 1;
}
