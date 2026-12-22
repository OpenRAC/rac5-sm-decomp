/* RAC5 role
 * Symbol: func_2040B8
 * Name: SetActorActive
 * Kind: descriptive
 * Subsystem: Actors / Activation
 * Confidence: medium
 * Behavior: Turns an actor on or off and stores the inverse of the switch in
 *   flag 0x20. Turning it on sets up its attached parts, registers its
 *   bounding box in one of two D_0027E978 tables chosen by size, and starts
 *   the sound that func_037DE8 returns for the selector. Turning it off
 *   releases the parts, unlinks the bounding node and stops the sound.
 * Evidence: func_089D30 supplies the two box corners, and a side longer than
 *   8 selects the second table. func_088940 is the positional sound start and
 *   func_088AA8 detaches the voice. The purpose of the helper func_036500 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2040B8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2040B8 */
typedef struct {
    float x, y, z;
} Vec3;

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
    char pad_00[0xCC];
    Node node;
    char pad_e4[0x104 - 0xE4];
    char *w104;
    unsigned int w108;
} State;

typedef struct {
    char pad_00[0x40];
    Table *table;
    unsigned char idx;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    int flags;
} Actor;

typedef struct {
    char pad_00[0x14];
    float v14;
    float v18;
    float v1C;
    float v20;
} Fx;

extern char D_00278980[];
extern char D_0027E978[];
extern void func_036500(char *object, char *hooks, unsigned int sel);
extern void func_0366B8(Vec3 *in);
extern void func_037100(char *a0, int a1);
extern int func_089D30(float *a, float *b, int c);
extern void func_09D490(void *kind, void *node, float *a, float *b, unsigned int flags);
extern unsigned int func_037DE8(unsigned int index);
extern void func_088940(void *obj, void *rec, void *p, int e, int f, int g, int h, int i, float a, float b, float c, float d);
extern void func_036D20(char *a0);
extern void func_036658(char *a0);
extern void func_036850(char *a0);
extern void func_088AA8(char *record);

static __inline__ void Unlink(Node *n)
{
    if (n->back != 0) {
        n->back->next = n->next;
        if (n->next == 0) {
            n->back = 0;
        } else {
            n->next->back = n->back;
            n->back = 0;
        }
    }
}

static __inline__ void Spawn(Actor *a, char **slot, Fx *rec)
{
    if (rec != 0)
        func_088940(a, rec, slot, 0, 0, 0, 0, 1, rec->v14, rec->v18, rec->v1C, rec->v20);
}

void func_2040B8(Actor *a, int on, unsigned int sel)
{
    State *s;
    Rec *r;
    int f;
    int v;
    int plain;
    unsigned int u;
    float p0[4];
    float p1[4];
    int kind;
    float dx;
    float dz;
    Fx *fx;
    Node *n;

    s = a->state;
    a->flags = (a->flags & ~0x20) | (((on ^ 1) & 1) << 5);
    if (on != 0) {
        func_036500((char *)a, D_00278980, sel);
        n = &s->node;
        func_0366B8((Vec3 *)a);
        func_037100((char *)a, 0);
        r = &a->table->recs[a->idx];
        f = a->flags & 0x1420;
        plain = f | 1;
        v = f | 0x81;
        if (r->w0C == 0)
            v = plain;
        if (r->w10 != 0)
            v |= 0x100;
        if (r->w14 != 0)
            v |= 0x200;
        if (a->table->b3F == 1)
            v |= 0x800;
        if ((unsigned int)a->flags >> 3 & 1)
            v |= 0x400;
        u = v | 0x10;
        if (func_089D30(p0, p1, n->w10)) {
            dx = p1[0] - p0[0];
            dz = p1[2] - p0[2];
            if (8.0f < dx || 8.0f < dz)
                kind = 1;
            else
                kind = 0;
            n->kind = kind;
            func_09D490(D_0027E978 + kind * 0x68, n, p0, p1, u);
        }
        s->w104 = 0;
        fx = (Fx *)func_037DE8(sel);
        s->w108 = (unsigned int)fx;
        Spawn(a, &s->w104, fx);
    } else {
        func_036D20((char *)a);
        func_036658((char *)a);
        func_036850((char *)a);
        Unlink(&s->node);
        func_088AA8(s->w104);
    }
}
