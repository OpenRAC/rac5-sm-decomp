/* RAC5 role
 * Symbol: func_05CFA0
 * Name: KeepContactAndDrawMarker
 * Kind: inferred
 * Subsystem: Collision / Contact marker
 * Confidence: medium
 * Behavior: Tests a contact record against two surface flags and a height
 *   limit, and copies the contact point to the output when it is accepted. It
 *   then places a marker a small distance along the contact normal with the
 *   surface helper object enabled only when no point was kept. Returns 1 when
 *   the point was kept and 0 otherwise.
 * Evidence: func_068B40 stores the enabled state in the helper object and
 *   func_068F58 draws its oriented shapes at the raised point along the
 *   normalized direction. The meaning of contact kind 2 and of the two
 *   override flags is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x05CFA0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x05CFA0 */
extern float sqrtf(float x);

typedef struct Bump {
    unsigned char pad0[0x24];
    void *p24;
} Bump;

typedef struct Owner {
    unsigned char pad0[0x40];
    Bump *p40;
} Owner;

typedef struct Q {
    float x;
    float y;
    float z;
    union {
        unsigned short h;
        unsigned char b;
    } fl;
    unsigned char pad0E[2];
    Owner *p10;
    int w14;
} Q;

typedef struct R {
    unsigned char pad0[0x18];
    float f18;
    unsigned char pad1C[8];
    unsigned char b24;
    unsigned char b25;
} R;

typedef struct World {
    unsigned char pad0[0xF4];
    int wF4;
} World;

typedef struct Root {
    World *w;
} Root;

typedef struct G {
    unsigned char pad0[0x58];
    Root *root;
} G;

extern float D_001C5858;
extern void func_068B40(char *object, int enabled);
extern void func_068F58(float t, void *o, float *pos, float *dir, int mode);

static __inline__ void CopyPoint(float *out, float *p)
{
    out[0] = p[0];
    out[1] = p[1];
    out[2] = p[2];
}

/* A surface response applies when its flags and height limit accept the contact; the point is then kept. */
static __inline__ int KeepPoint(Q *q, R *r, float *p, float *out)
{
    if (q->fl.h & 4) {
        if (r->b25) {
            CopyPoint(out, p);
            return 1;
        }
        return 0;
    }
    if (r->b24) {
        CopyPoint(out, p);
        return 1;
    }
    if (r->f18 <= q->y && ((q->fl.b ^ 1) & 1)) {
        CopyPoint(out, p);
        return 1;
    }
    return 0;
}

static __inline__ int TestContact(Q *q, R *r, void *k, float *p, float *out)
{
    int kept = 0;

    if (q->w14 != 2 || q->p10->p40->p24 != k)
        kept = KeepPoint(q, r, p, out);
    return kept;
}

int func_05CFA0(G *g, float *p, Q *q, float *out, void *ex, R *r, void *k)
{
    int count;
    float v[3];
    float n[3];
    float len;

    count = 0;
    count += TestContact(q, r, k, p, out);
    v[0] = p[0] + q->x * 0.01f;
    v[1] = p[1] + q->y * 0.01f;
    v[2] = p[2] + q->z * 0.01f;
    func_068B40((char *)ex, count == 0);
    len = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z);
    len = 1.0f / len;
    n[0] = len * q->x;
    n[1] = len * q->y;
    n[2] = len * q->z;
    func_068F58(D_001C5858, ex, v, n, g->root->w->wF4 - 1);
    return count != 0;
}
