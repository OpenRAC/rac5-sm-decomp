/* LEVEL_01:0x0ED1F8 -- emit the node's particle records through PAR_Emit, building
 * one on-stack vector record per emit call with a static inline vector copy. */
typedef struct { float x, y, z; } V3;
typedef struct {
    float w;
    V3 a;
    V3 b;
    int c;
    int d;
} Rec;
typedef struct {
    char pad0[8];
    char *pts;
    unsigned short a;
    unsigned short b;
} Hdr;
typedef struct Node {
    Hdr *h;
    struct Node *next;
    char pad8[0xC];
    struct { char p[0x14]; float f14; } *q;
} Node;
typedef struct {
    V3 p;
    V3 q;
    float r;
    float s;
} In;
static __inline__ void Cp(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}
extern V3 D_00217E78;
extern Rec *func_097690(int *ok, Node *n, int k);

void func_0ED1F8(Node *n, In *in, int flag)
{
    int ok0, ok1, ok2;
    Rec *r;
    Rec *r1;
    Rec *r2;
    float *q;
    char *e;
    V3 v;
    float w;

    if (flag != 0 && n->next != n) {
        e = n->h->pts + (n->h->a + n->h->b - 1) * 0x24;
        w = *(float *)e;
        v = *(V3 *)(e + 4);
        r = func_097690(&ok0, n, 1);
        if (ok0 == 0)
            return;
        r->w = w;
        Cp(&r->a, &v);
        Cp(&r->b, &D_00217E78);
        r->c = 0;
        r->d = 0;
        r1 = func_097690(&ok1, n, 1);
        if (ok1 == 0)
            return;
        r1->w = 1.0f;
        Cp(&r1->a, &in->p);
        Cp(&r1->b, &D_00217E78);
        r1->c = 0;
        r1->d = 0;
    }
    r2 = func_097690(&ok2, n, 1);
    if (ok2 != 0) {
        q = (float *)n->q;
        r2->w = 1.0f;
        Cp(&r2->a, &in->p);
        Cp(&r2->b, &in->q);
        *(float *)&r2->c = in->r;
        *(float *)&r2->d = in->s + q[5];
    }
}
