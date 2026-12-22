/* RAC5 role
 * Symbol: func_165140
 * Name: ReinsertObjectNode
 * Kind: descriptive
 * Subsystem: World / Spatial grid
 * Confidence: medium
 * Behavior: Builds a flag word from the object's flags, its selected
 *   configuration record and two mode bytes, then asks func_07B530 for the
 *   lower and upper bounds of the node's owner. When bounds exist it unlinks
 *   the node from its list, picks region 1 if the X or Z extent is above 8
 *   units and region 0 otherwise, and passes the node, bounds and flags to
 *   func_08E1C0. Without bounds it only unlinks the node.
 * Evidence: The two vectors written by func_07B530 are subtracted per axis
 *   and compared with 8.0, and the result indexes the 0x68-byte entries of
 *   D_0021C478 given to func_08E1C0. The meaning of the single flag bits is
 *   still unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x165140; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x165140 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *owner_10;
    struct Node *prev_14;
    char pad_18[0xAB];
    unsigned char live_C3;
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char sel_45;
    char pad_46[0x12];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_0021C478[];
extern int func_07B530(void *a, void *b, void *c);
extern void func_08E1C0(Entry *e, Node *n, Vec4 *a, Vec4 *b, int fl);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void insertNode(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->far_0F = idx;
    func_08E1C0(&D_0021C478[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void func_165140(Obj *o)
{
    Node *n;
    Rec *rec;
    Vec4 lower;
    Vec4 upper;
    unsigned int flags;
    unsigned int extra;
    unsigned int mask;

    n = o->node_58;
    rec = &o->cfg_40->recs_04[o->idx_44];
    flags = (o->flags_64 & 0x1420) | 1 | (rec->a_0C != 0 ? 0x80 : 0);
    if (rec->b_10 != 0) flags |= 0x100;
    if (rec->c_14 != 0) flags |= 0x200;
    if (o->cfg_40->sel_3F == 1) flags |= 0x800;
    if ((o->flags_64 >> 3) & 1) flags |= 0x400;
    extra = (o->sel_45 == 1) ? 0x1000 : 0;
    mask = flags | extra;

    if (func_07B530(&lower, &upper, n->owner_10)) {
        insertNode(n, &lower, &upper, mask, isFar(&lower, &upper));
    } else {
        unlinkNode(n);
    }
}
