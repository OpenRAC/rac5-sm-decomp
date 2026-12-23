/* RAC5 role
 * Symbol: func_16E210
 * Name: PushProbesOutOfSolids
 * Kind: descriptive
 * Subsystem: Collision / Probe correction
 * Confidence: medium
 * Behavior: Goes through a list of sphere probes. For each one it asks for a
 *   primitive-based object that the sphere touches; if there is one, the probe
 *   position is pushed out of it, the owner is placed at the corrected point
 *   lowered by the radius, and the function returns. Otherwise it collects the
 *   objects around the probe from two pools and does the same with the first
 *   one that is on an allowed layer and has a collision mesh, then goes on
 *   with the next probe.
 * Evidence: func_01CD48 returns the touched object, func_01F5C0 and
 *   func_118E70 receive the probe position, the shape and the radius, and
 *   func_09C170 fills the list D_00246CC8 from the pools of D_00246BF8. The
 *   meaning of the layer numbers is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16E210; one complete USA placement
 */

/* LEVEL_02.REL:0x16E210 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Target {
    char pad00[0x30];
    Vec3 pos;
} Target;

typedef struct Handle {
    Target *target;
} Handle;

typedef struct Probe {
    Handle *handle;
    char pad04[0x10];
    Vec3 pos;
    float radius;
    char pad24[8];
} Probe;

typedef struct Prim Prim;

typedef struct Prof {
    unsigned char count;
    char pad01[3];
    Prim *prims;
} Prof;

typedef struct Slot {
    char pad00[0xC];
    Prof *prof[2];
    void *mesh;
    char pad18[0x1C];
} Slot;

typedef struct Info {
    char pad00[4];
    Slot *slots;
    char pad08[0x37];
    unsigned char layer;
} Info;

typedef struct Obj {
    float matrix[16];
    Info *info;
    unsigned char slot;
} Obj;

typedef struct Ref {
    int w00;
    Obj *obj;
} Ref;

typedef struct Cell {
    char pad00[0x68];
} Cell;

typedef struct Box {
    Vec3 lo;
    float padC;
    Vec3 hi;
    float pad1C;
} Box;

extern "C" {
extern Cell D_00246BF8[2];
extern Ref **D_00246CC8;

extern int func_01CD48(Obj **out, int max, Vec3 *pos, int a, int b, int mask, int index, float r);
extern void func_01F5C0(Vec3 *pos, Prim *prims, int count, Obj *o, float r);
extern int func_118E70(Vec3 *pos, void *mesh, Obj *o, float r);
extern int func_09C170(Ref **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
void func_16E210(Probe *probes, unsigned int n);
}

static inline void Copy3(Vec3 *out, const Vec3 *src)
{
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

static inline void SetBox(Box *b, const Vec3 *pos, float r)
{
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;

    b->lo.x = x - r;
    b->lo.y = y - r;
    b->lo.z = z - r;
    b->hi.x = x + r;
    b->hi.y = y + r;
    b->hi.z = z + r;
}

static inline Ref **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Ref **list = D_00246CC8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_09C170(list, &D_00246BF8[i], lo, hi, a, b);
    return list;
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline unsigned int LayerBit(const Info *info)
{
    return 1U << info->layer;
}

void func_16E210(Probe *probes, unsigned int n)
{
    Box box;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Obj *hit;
    unsigned int i;

    for (i = 0; i < n; i++) {
        Probe *e = &probes[i];
        Target *t = e->handle->target;
        float r = e->radius;
        Vec3 *pos = &e->pos;
        Ref **p;
        Ref **end;
        Ref **list;
        Ref **base;
        int count;

        if (func_01CD48(&hit, 1, pos, 0xA9, 0x81, 0x8032, 0, r)) {
            Prof *prof = hit->info->slots[hit->slot].prof[0];

            if (prof) {
                func_01F5C0(pos, prof->prims, prof->count, hit, r);
                Copy3(&t->pos, pos);
                t->pos.y -= r;
                return;
            }
        }
        SetBox(&box, pos, r);
        list = Gather(&box.lo, &box.hi, 0x229, 0x201);
        base = D_00246CC8;
        count = list - base;
        p = base;
        end = base + count;
        for (; p != end; p++) {
            Obj *o = (*p)->obj;

            if (LayerBit(o->info) & 0x8032) {
                void *mesh = o->info->slots[o->slot].mesh;

                if (mesh) {
                    func_118E70(pos, mesh, o, r);
                    Copy3(&t->pos, pos);
                    t->pos.y -= r;
                    break;
                }
            }
        }
    }
}
