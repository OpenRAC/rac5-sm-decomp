/* RAC5 role
 * Symbol: func_16AA98
 * Name: UpdateFallOntoPath
 * Kind: inferred
 * Subsystem: Enemies / Path movement
 * Confidence: medium
 * Behavior: Advances the state timer and leaves for mode 0x17 after more
 *   than 300 calls. Otherwise it moves the actor, keeps its height at or above
 *   about 26.68, and checks its path state. When it touched something on the
 *   path and lies more than 0.2 units away from its path point in the plane,
 *   it calls the definition's callback; when it reached the ground off the
 *   path it switches to mode 0x16 and refreshes one zone flag. It then reports
 *   the old and new path point to func_16B840.
 * Evidence: func_035200 returns the position of a numbered path point,
 *   func_16F9F8 tests the position against a zone, and func_1698B8 is called
 *   with the old and the new mode by the neighbouring state handlers. The
 *   names of the modes and of the callback are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16AA98; one complete USA placement
 */

/* LEVEL_02.REL:0x16AA98 */
typedef struct { float x, y, z, w; } V4;
typedef struct Info {
    char pad0[0x14];
    void *link;
    char pad1[0x20 - 0x18];
    char floor[0x4C - 0x20];
    unsigned char b4C;
    char pad2[0x59 - 0x4D];
    unsigned char b59;
} Info;
typedef struct Node {
    char pad0[0x5C];
    void *h5C;
} Node;
typedef struct Obj {
    char pad0[0x30];
    V4 pos;
    struct Def *def;
    char pad2;
    unsigned char b45;
    char pad3[0x54 - 0x46];
    Info *info;
    Node *node;
    char pad4[0x70 - 0x5C];
    float age;
} Obj;
typedef struct Def {
    char pad0[0x20];
    int (*fn)(Obj *o, int a, int b, int c, int d, int e, float f);
} Def;

extern const int D_00234AA0[];

extern void func_038800(Obj *o, Node *n);
extern void func_1698B8(Obj *o, int a, int b);
extern void func_15DAB8(void *h, int mask, int bits);
extern int func_037740(Obj *o, const int *excluded, unsigned int count, Obj **other);
extern int func_034688(void *floor, V4 *pos, int z);
extern int func_035200(void *floor, V4 *out, int k);
extern int func_16F9F8(void *link, V4 *pos);
extern void func_16B840(Obj *o, int a, int b);

static __inline__ float DistSqXZ(const V4 *a, const V4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void func_16AA98(Obj *o)
{
    V4 q;
    Info *info;
    Node *node;
    int st;
    int k;

    info = o->info;
    node = o->node;
    if (o->age++ > 300.0f) {
        func_038800(o, node);
        func_1698B8(o, o->b45, 0x17);
        return;
    }
    k = info->b4C;
    func_15DAB8(node->h5C, -1, 8);
    st = func_037740(o, D_00234AA0, 4, 0);
    func_15DAB8(node->h5C, -9, 0);
    if (o->pos.y < 26.680999755859375f) {
        o->pos.y = 26.680999755859375f;
        st = 1;
    }
    if (func_034688(info->floor, &o->pos, 0) != 0 && (unsigned)(st - 1) < 2) {
        q = o->pos;
        func_035200(info->floor, &q, info->b4C);
        if (0.04000000283122063f < DistSqXZ(&o->pos, &q)) {
            func_038800(o, node);
            o->def->fn(o, 0, 1, 0, 0, 0, 1.0f);
            return;
        }
    } else if (st == 1) {
        func_1698B8(o, o->b45, 0x16);
        func_034688(info->floor, &o->pos, 0);
        info->b59 = info->b59 & 0xF7;
        if (func_16F9F8(info->link, &o->pos))
            info->b59 = info->b59 | 8;
    }
    func_16B840(o, k, info->b4C);
}
