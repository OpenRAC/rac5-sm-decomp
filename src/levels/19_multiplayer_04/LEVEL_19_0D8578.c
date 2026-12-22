/* RAC5 role
 * Symbol: func_0D8578
 * Name: EmitTrailPoint
 * Kind: descriptive
 * Subsystem: Particles / Trails
 * Confidence: medium
 * Behavior: Appends one point record to a particle group, with a position, a
 *   second vector, a value, and another value added to one kept by the group.
 *   When the flag is set and the group already has records, first appends one
 *   record at the last point's position and one at the new position, both with
 *   a fixed second vector and zero in the last two fields.
 * Evidence: func_0886B0 is this module's PAR_Emit for a particle group and
 *   each result is checked before the record is written. The last point is
 *   found from the group's start and count with a record size of 0x24 bytes.
 *   The two extra records look like a break between two separate trails; that
 *   use, and the role of D_001CDF38, need the drawing code to confirm.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0D8578; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0D8578 */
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
extern V3 D_001CDF38;
extern Rec *func_0886B0(int *ok, Node *n, int k);

void func_0D8578(Node *n, In *in, int flag)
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
        r = func_0886B0(&ok0, n, 1);
        if (ok0 == 0)
            return;
        r->w = w;
        Cp(&r->a, &v);
        Cp(&r->b, &D_001CDF38);
        r->c = 0;
        r->d = 0;
        r1 = func_0886B0(&ok1, n, 1);
        if (ok1 == 0)
            return;
        r1->w = 1.0f;
        Cp(&r1->a, &in->p);
        Cp(&r1->b, &D_001CDF38);
        r1->c = 0;
        r1->d = 0;
    }
    r2 = func_0886B0(&ok2, n, 1);
    if (ok2 != 0) {
        q = (float *)n->q;
        r2->w = 1.0f;
        Cp(&r2->a, &in->p);
        Cp(&r2->b, &in->q);
        *(float *)&r2->c = in->r;
        *(float *)&r2->d = in->s + q[5];
    }
}
