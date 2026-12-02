/* USA LEVEL_05.REL:0x16BF40, 376 bytes. Shared collision-grid update
 * for FlyingHypo and the Challax MedicBot and TMRobotHeadC classes.
 * Pinned GCC and SN link reproduce all three bodies with zero differing
 * words. Reopen when the strict resolver accepts the reviewed local call
 * and pool bindings for both placements in LEVEL_06.REL.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int record_0C;
    int record_10;
    int record_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;
    char pad_08[0x37];
    unsigned char mode_3F;
} Cfg;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char pool_index;
    void *owner;
    struct Node **prev_link;
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0x13];
    Node *proxy;
    char pad_5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_0021B3F8[];
extern int func_07F460(void *a, void *b, void *c);
extern void func_092C68(Entry *e, Node *n, Vec3 *a, Vec3 *b, unsigned int fl);

static __inline__ void unlinkProxy(Node *n)
{
    if (n->prev_link != 0) {
        *n->prev_link = n->next;
        if (n->next != 0) {
            n->next->prev_link = n->prev_link;
        }
        n->prev_link = 0;
    }
}

static __inline__ void insertProxy(Node *n, Vec3 *a, Vec3 *b, unsigned int fl, int idx)
{
    unlinkProxy(n);
    n->pool_index = idx;
    func_092C68(&D_0021B3F8[idx], n, a, b, fl);
}

static __inline__ int selectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void func_16BF40(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &o->model->records[o->model_index];
    n = o->proxy;
    base = o->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->record_0C == 0) {
        fl = alt;
    }
    if (rec->record_10 != 0) {
        fl |= 0x100;
    }
    if (rec->record_14 != 0) {
        fl |= 0x200;
    }
    if (o->model->mode_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x1010;
    if (func_07F460(&p0, &p1, n->owner)) {
        insertProxy(n, &p0, &p1, fl2, selectPool(&p0, &p1));
    } else {
        unlinkProxy(n);
    }
}
