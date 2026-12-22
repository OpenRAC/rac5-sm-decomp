/* RAC5 role
 * Symbol: func_0E4360
 * Name: OrientRingElements
 * Kind: inferred
 * Subsystem: Level 01 / Element ring
 * Confidence: medium
 * Behavior: Stores a source object and two rate values in a ring record,
 *   then visits every element of every node. It copies each element's rest
 *   position, adds the anchor position, and computes the normalised direction
 *   from the element to the source. It rotates the fixed vector D_0022CE08
 *   about that direction by 45 degrees times the running index minus two,
 *   copying it unrotated for index two, and scales the result.
 * Evidence: func_12A4A0 builds a rotation matrix and transforms a vector by
 *   it; the factor 0.7853982 is a quarter of pi. The element stride is 0x40
 *   and nodes are linked in a ring. What the elements represent is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0E4360; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0E4360 */
typedef struct Elem {
    char pad0[0x10]; float a[3]; char pad1c[0xC]; float src[3]; float q[3];
} Elem;
typedef struct Node {
    char pad0[4]; struct Node *next; Elem *base; unsigned short first; unsigned short last;
} Node;
typedef struct Pos { char pad0[0x30]; float p[3]; } Pos;
typedef struct Aux { char pad0[0x1C]; float f1c; } Aux;
typedef struct Ring {
    char pad0[4]; Node *next; char pad8[0xC]; int w14; Pos *w18; float f1c; float f20;
    char pad24[4]; float f28; Pos *p2c; Aux *p30;
} Ring;

extern float D_0022CE08[3];
extern float sqrtf(float);
extern void func_12A4A0(float *q, float *g, float *s);

static inline void vcopy(float *o, float *a)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

static inline void vadd(float *o, float *a, float *b)
{
    o[0] = a[0] + b[0];
    o[1] = a[1] + b[1];
    o[2] = a[2] + b[2];
}

static inline void vsub(float *o, float *a, float *b)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static inline void vscale(float *o, float k)
{
    o[0] *= k;
    o[1] *= k;
    o[2] *= k;
}

static inline void vnorm(float *v)
{
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];

    if (!(l < 2.3841858e-7f)) {
        vscale(v, 1.0f / sqrtf(l));
    }
}

void func_0E4360(Ring *r, Pos *e, float scale, float f28)
{
    Node *n;
    Elem *el;
    Elem *end;
    int idx = 0;
    float v[3];

    r->f28 = f28;
    r->w14 = 1;
    r->w18 = e;
    r->f20 = r->p30->f1c;
    for (n = r->next; n != (Node *)r; n = n->next) {
        el = n->base + n->first;
        end = el + n->last;
        do {
            vcopy(el->a, el->src);
            vadd(el->a, el->a, r->p2c->p);
            vsub(v, e->p, el->a);
            vnorm(v);
            if (idx == 2)
                vcopy(el->q, D_0022CE08);
            else
                ((void (*)(float *q, float *g, float *s, float ang))func_12A4A0)(el->q, D_0022CE08, v, (idx - 2) * 0.7853982f);
            vscale(el->q, scale);
            el++;
            idx++;
        } while (el != end);
    }
}
