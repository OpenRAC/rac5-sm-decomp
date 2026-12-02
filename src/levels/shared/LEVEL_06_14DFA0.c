/* USA LEVEL_06.REL:0x14DFA0. This 376-byte class callback updates the
 * collision proxy at descriptor offset 0x28. The pinned GNU EE build is
 * exact in Challax. The default link in Quodrona first differs at +0x8C.
 * Reviewed local call and data bindings reproduce six placements in
 * isolated links. Reopen when the level gate can validate both Rykan V
 * placements of one source together with their shared bindings.
 */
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

extern char D_0021C478[];
extern int func_07B530(void *a, void *b, void *c);
extern void func_08E1C0(void *pool, void *node, float *lo, float *hi, unsigned int flags);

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

static __inline__ void insertProxy(Node *n, float *a, float *b, unsigned int fl, int idx)
{
    unlinkProxy(n);
    n->pool_index = idx;
    func_08E1C0(D_0021C478 + idx * 0x68, n, a, b, fl);
}

static __inline__ int selectPool(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void func_14DFA0(void *actor)
{
    Obj *o = actor;
    Node *n;
    Rec *rec;
    float p0[3];
    float p1[3];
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
    fl2 = fl | 0x10;
    if (func_07B530(p0, p1, n->owner)) {
        insertProxy(n, p0, p1, fl2, selectPool(p0, p1));
    } else {
        unlinkProxy(n);
    }
}
