/* RAC5 role
 * Symbol: func_1BC5F8
 * Name: MoveActorAndPlaceEffect
 * Kind: inferred
 * Subsystem: Gameplay / Actor movement
 * Confidence: medium
 * Behavior: Rotates the actor's matrix by its stored angles, computes the
 *   next position from the stored offset and stops through func_1BC540 when
 *   that position is too low or when either collision query reports a hit.
 *   Otherwise it lowers the vertical offset by D_002708A8, moves the actor and
 *   gathers draw flags from its record. If func_089D30 accepts the segment, it
 *   unlinks the effect node, picks one of two table rows by the distance moved
 *   and calls func_09D490 to place it; if not, it only unlinks the node.
 * Evidence: func_021658 is the mesh contact query and receives the
 *   normalised direction and its length; func_136250 multiplies the actor's
 *   matrix; the node's next and back links are rewritten in both final paths.
 *   What the effect looks like and the meaning of the individual flags are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BC5F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BC5F8 */
typedef struct {
    int pad_00[3];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char b3F;
} Table;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char kind;
    int w10;
    struct Node *back;
} Node;

typedef struct {
    char pad_00[4];
    Node node;
    float link[3];
    float f28[3];
    float f34;
} State;

typedef struct {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    Table *table;
    unsigned char idx;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    int flags;
} Actor;

typedef struct {
    char pad_00[0x54];
    char *p54;
} World;

extern World *D_00251E14;
extern float D_002708A8;
extern char D_0027E978[];

extern void func_135320(float t, float *m, float *v);
extern void func_136250(Actor *a, Actor *b, float *m);
extern void func_1BC510(char *object, int enabled);
extern int func_020148(float t, float *a, float *b, float *c, int d, int e);
extern int func_021658(float len, float *out, float *p1, float *pos, float *dir, int a, int b, int c);
extern void func_1BC540(Actor *a);
extern int func_089D30(float *a, float *b, int c);
extern void func_09D490(void *kind, void *node, float *a, float *b, unsigned int flags);
extern float sqrtf(float x);

static __inline__ char *Row(int i)
{
    return D_0027E978 + i * 0x68;
}

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ void PlaceEffect(int row, Node *n, float *dir, float *end, unsigned int flags)
{
    func_09D490(Row(row), n, dir, end, flags);
}

void func_1BC5F8(Actor *a)
{
    State *st;
    Node *n;
    float *link;
    Rec *r;
    float mat[12];
    float q[4];
    float hit[4];
    float v[4];
    float p1[8];
    float out[4];
    float len2;
    float len;
    float inv;
    float t;
    float dx;
    float dz;
    int f;
    unsigned int plain;
    unsigned int flags;
    int kind;
    int row;
    float *pp;
    float *dir;

    st = a->state;
    link = st->link;
    func_135320(st->f34, mat, st->f28);
    func_136250(a, a, mat);
    Add3(q, a->pos, link);
    if (a->pos[1] <= *(float *)(D_00251E14->p54 + 0x28))
        goto done;
    func_1BC510((char *)a, 0);
    if (func_020148(0.15000000596046448f, q, hit, q, 0x28, 0) != 0)
        goto done;
    Copy3(v, link);
    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 2.3841857910156250e-07f) {
        len = 0.0f;
    } else {
        t = sqrtf(len2);
        inv = 1.0f / t;
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
        len = t;
    }
    pp = p1;
    if (func_021658(len, out, pp, &a->pos[0], v, 0x28, 0, 0) != 0) {
done:
        func_1BC540(a);
        return;
    }
    n = &st->node;
    st->link[1] = st->link[1] - D_002708A8;
    Copy3(a->pos, q);
    f = a->flags & 0x1420;
    r = &a->table->recs[a->idx];
    plain = f | 1;
    flags = plain;
    if (r->w0C != 0)
        flags = f | 0x81;
    if (r->w10 != 0)
        flags |= 0x100;
    if (r->w14 != 0)
        flags |= 0x200;
    if (a->table->b3F == 1)
        flags |= 0x800;
    if ((unsigned int)a->flags >> 3 & 1)
        flags |= 0x400;
    if (func_089D30(v, pp, n->w10)) {
        dx = p1[0] - v[0];
        dz = p1[2] - v[2];
        if (8.0f < dx || 8.0f < dz)
            kind = 1;
        else
            kind = 0;
        row = kind;
        dir = v;
        if (n->back != 0) {
            n->back->next = n->next;
            if (n->next == 0) {
                n->back = 0;
            } else {
                n->next->back = n->back;
                n->back = 0;
            }
        }
        n->kind = kind;
        PlaceEffect(row, n, dir, p1, flags);
        return;
    }
    if (n->back != 0) {
        n->back->next = st->node.next;
        if (st->node.next == 0) {
            n->back = 0;
            return;
        }
        st->node.next->back = n->back;
        n->back = 0;
    }
    return;
}
