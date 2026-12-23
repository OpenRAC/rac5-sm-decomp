/* RAC5 role
 * Symbol: func_01EE58
 * Name: SweepSphereAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: medium
 * Behavior: Tests a moving sphere against the level's mesh and against every
 *   registered collision proxy that lies along its path, and shortens the
 *   travel fraction at each hit. Kind 2 proxies that belong to the object to
 *   skip are ignored. The contact record receives the kind and the owner of
 *   the last proxy hit (kind 1 for the level itself); for a hit on a part the
 *   two index fields are cleared. When anything was hit the shortened value is
 *   written to the output. Returns 1 for a hit and 0 otherwise.
 * Evidence: func_107B28 tests against a mesh and func_01E718 against a list
 *   of simple shapes, both write the fraction through their first parameter;
 *   func_08B8C8 collects the proxies of one pool. The two integer filters are
 *   not explained.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x01EE58; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x01EE58 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct Mesh;

typedef struct {
    unsigned char part_00;
    char pad_01[3];
    Mesh *mesh_04;
} Part;

typedef struct {
    char pad_00[0xC];
    Part *part_0C;
    int w_10;
    Mesh *mesh_14;
    char pad_18[0x34 - 0x18];
} Entry;

typedef struct {
    int w_00;
    Entry *entries_04;
    Mesh *mesh_08;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model_40;
    unsigned char idx_44;
} Obj;

typedef struct {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char pool_03;
    Obj *owner_04;
} Proxy;

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    unsigned short row_00;
    unsigned short column_02;
    Obj *owner_04;
    int kind_08;
} HitRef;

typedef struct {
    Vec3 point_00;
    HitRef ref_0C;
} Contact;

extern Proxy **D_001FCC48;
extern Pool D_001FCB78[2];
extern Mesh *D_001DA19C;

extern int func_107B28(float *t, Contact *contact, HitRef *ref, Vec3 *from, Vec3 *dir, Mesh *mesh, float radius, int flags);
extern int func_08B8C8(Proxy **list, Pool *pool, Vec3 *from, Vec3 *dir, float radius, int a, int b);
extern int func_01E718(float *t, Contact *contact, Vec3 *from, Vec3 *dir, Mesh *mesh, int part, float radius, Obj *o);

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int Collect(Vec3 *from, Vec3 *dir, float radius, int a, int b)
{
    Proxy **list;
    Pool *pool;

    list = D_001FCC48;
    pool = D_001FCB78;
    do {
        list += func_08B8C8(list, pool, from, dir, radius, a, b);
        pool++;
    } while (pool < D_001FCB78 + 2);
    return list - D_001FCC48;
}

static inline void GetMesh(Proxy *proxy, Obj **owner, Mesh **mesh, Part **part)
{
    Entry *entry;
    Obj *o;

    switch (proxy->kind_02) {
    case 2:
        o = proxy->owner_04;
        entry = &o->model_40->entries_04[o->idx_44];
        *mesh = entry->mesh_14;
        *part = entry->part_0C;
        *owner = o;
        break;
    case 3:
        *owner = proxy->owner_04;
        *mesh = (*owner)->model_40->mesh_08;
        *part = 0;
        break;
    case 4:
        *owner = proxy->owner_04;
        *mesh = (*owner)->model_40->mesh_08;
        *part = 0;
        break;
    default:
        *mesh = 0;
        *part = 0;
        break;
    }
}

int func_01EE58(float *out, Contact *contact, Vec3 *from, Vec3 *dir, float radius, int a, int b, Obj *skip)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    float t;
    Proxy **it;
    Proxy **end;
    Proxy *proxy;
    Obj *o;
    Mesh *mesh;
    Part *part;
    int count;
    int hit;

    hit = 0;
    t = radius;
    if (func_107B28(&t, contact, &contact->ref_0C, from, dir, D_001DA19C, radius, 0) != 0) {
        hit = 1;
        contact->ref_0C.kind_08 = 1;
    }
    count = Collect(from, dir, radius, a, b);
    it = D_001FCC48;
    end = it + count;
    for (; it != end; it++) {
        proxy = *it;
        if (proxy->kind_02 == 2 && proxy->owner_04 == skip) {
            continue;
        }
        GetMesh(proxy, &o, &mesh, &part);
        if (mesh != 0) {
            if (func_107B28(&t, contact, &contact->ref_0C, from, dir, mesh, radius, 0) != 0) {
                hit = 1;
                contact->ref_0C.kind_08 = proxy->kind_02;
                contact->ref_0C.owner_04 = proxy->owner_04;
            }
        } else if (part != 0) {
            if (func_01E718(&t, contact, from, dir, part->mesh_04, part->part_00, radius, o) != 0) {
                hit = 1;
                contact->ref_0C.kind_08 = proxy->kind_02;
                contact->ref_0C.owner_04 = proxy->owner_04;
                contact->ref_0C.row_00 = 0;
                contact->ref_0C.column_02 = 0;
            }
        }
    }
    if (hit != 0) {
        *out = t;
    }
    return hit;
}
}
