/* RAC5 role
 * Symbol: func_16CC70
 * Name: InitBeamState
 * Kind: inferred
 * Subsystem: Effects / Target beam
 * Confidence: low
 * Behavior: Resets the object's mode byte and two flag bits and fills its
 *   state record with default values and the start vector D_00201A58. It then
 *   has func_1B8D70 build two groups of records from a constant description.
 *   If the record has no handle yet and func_07E810 supplies two end points,
 *   it chooses one of two entries of D_00216E78, depending on whether the
 *   points lie more than 8 units apart in x or z, and starts it between them.
 * Evidence: func_1B8D70 loops over a count stored in D_001F1768 and writes
 *   20-byte records with random values, and func_0919C8 receives the chosen
 *   entry, the record and both points. That the entry is a beam or trail
 *   effect is a guess from the two end points.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x16CC70; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x16CC70 */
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

typedef struct Node {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char far_03;
    void *arg_04;
    char pad_08[8];
    int w_10;
    float f_14;
    int w_18;
    Vec3 v_1C;
    int w_28;
    Vec3 v_2C;
    char pad_38[0x28];
} Node;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
    char pad_46[0x12];
    Node *node_58;
    char pad_5C[8];
    int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Vec3 D_00201A58;
extern char D_001F1768[];
extern Entry D_00216E78[];
extern void func_1B8D70(void *a, void *b, void *c);
extern int func_07E810(void *a, void *b, void *c);
extern void func_0919C8(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ int IsUnset(unsigned short id)
{
    return id == 0xFFFF;
}
static __inline__ void Clear(Vec3 *v)
{
    v->z = 0.0f;
    v->x = 0.0f;
    v->y = 0.0f;
}

void func_16CC70(Obj *o)
{
    Node *n;
    Vec4 p0;
    Vec4 p1;
    int which;

    o->flags_64 = o->flags_64 & ~0x10;
    n = o->node_58;
    o->mode_45 = 0;
    o->flags_64 = o->flags_64 & ~0x20;
    n->f_14 = 1.0f;
    n->w_10 = 0;
    n->w_18 = 0;
    n->w_28 = 0;
    n->v_2C = D_00201A58;
    Clear(&n->v_1C);
    func_1B8D70((char *)n + 0x38, (char *)n + 0x60, D_001F1768);
    if (IsUnset(n->id_00)) {
        if (func_07E810(&p0, &p1, n->arg_04)) {
            which = IsFar(&p0, &p1);
            n->far_03 = which;
            func_0919C8(&D_00216E78[which], n, &p0, &p1, 0x1411);
        }
    }
}
