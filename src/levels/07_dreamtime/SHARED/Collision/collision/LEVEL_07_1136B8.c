/* RAC5 role
 * Symbol: func_1136B8
 * Name: CreateMeshRecord
 * Kind: descriptive
 * Subsystem: Resources / Mesh
 * Confidence: high
 * Behavior: Builds a 0x6C-byte runtime record from a mesh file whose tag and
 *   version 8 are checked. It links the point, element and optional index
 *   tables, allocates one pointer per index run, copies the counts and bounds,
 *   and stores the extent between two corners. Each element's 32-bit material
 *   key is replaced by the value and index found in the sorted global material
 *   table, or by zeros when the key is absent. It returns the record, or 0
 *   when no material table exists, an allocation fails or the header is
 *   rejected.
 * Evidence: The search compares each key with the entries of D_0021B0A4 up
 *   to the count in D_0021B0A0 and stops at the first larger key. Unmatched
 *   keys are gathered in a local list of up to 256 entries that nothing reads
 *   afterwards, and func_113CD8 receives the record on failure. The purpose of
 *   the point table entries is still unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1136B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1136B8 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct V4 {
    float x, y, z, w;
} V4;

typedef struct Hdr {
    char magic[4];
    int ver;
    int nA;
    int nB;
    int w10;
    int n14;
    int w18;
    int w1C;
    int w20;
    V3 v24;
    V3 v30;
    V3 v3C;
    V4 v48;
} Hdr;

typedef struct Ent {
    char pad0[0x48];
    union {
        unsigned int key;
        struct {
            unsigned short a;
            short b;
        } s;
    } u;
} Ent;

typedef struct Mat {
    unsigned int key;
    unsigned short val;
    char pad6[10];
} Mat;

typedef struct Rec {
    int w0;
    int w4;
    void *p8;
    Ent *pC;
    unsigned short *p10;
    unsigned short **p14;
    unsigned short *p18;
    int w1C;
    int w20;
    int w24;
    V3 v28;
    V3 v34;
    V3 v40;
    V3 d4C;
    V4 q58;
    int w68;
} Rec;

extern int D_0021B0A0[1];
extern Mat *D_0021B0A4[1];
extern char D_0022C398[];
extern char D_0022C3B8[];

extern void *func_1127F0(int size, int zero, char *file, int line);
extern void func_113CD8(char *record);
extern int memcmp(const void *a, const void *b, unsigned int n);

static __inline__ void V3Sub(V3 *d, V3 *a, V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

void *func_1136B8(char *cur)
{
    Hdr *in;
    Rec *r;

    if (D_0021B0A4[0] == 0)
        return 0;
    r = (Rec *)func_1127F0(0x6C, 0xD, D_0022C398, 0xA7);
    if (r == 0)
        return 0;
    in = (Hdr *)cur;
    {
        int ok = 0;
        int i;
        int j;
        int k;
        int n;
        unsigned short *t;
        Ent *e;
        unsigned int missing[256];

        r->p8 = 0;
        r->pC = 0;
        r->p10 = 0;
        cur += sizeof(Hdr);
        r->p14 = 0;
        r->p18 = 0;
        r->w68 = 0;
        if (memcmp(in, D_0022C3B8, 4) == 0 && in->ver == 8 && in->nB != 0) {
            r->p8 = cur;
            cur += in->nA * 12;
            r->pC = (Ent *)cur;
            cur += in->nB * sizeof(Ent);
            if (in->n14 != 0) {
                r->p18 = (unsigned short *)cur;
                cur += in->n14 * sizeof(unsigned short);
                r->p10 = r->p18;
                r->p14 = (unsigned short **)func_1127F0(in->n14 << 2, 0xD, D_0022C398, 0xE5);
                if (r->p14 == 0)
                    goto done;
                t = r->p10 + in->n14;
                for (k = 0; k < in->n14; k++) {
                    r->p14[k] = t;
                    t += r->p10[k];
                }
            }
            r->w1C = in->w18;
            r->w20 = in->w1C;
            r->w24 = in->w20;
            r->v28 = in->v24;
            r->v34 = in->v30;
            r->v40 = in->v3C;
            r->q58 = in->v48;
            V3Sub(&r->d4C, &r->v40, &r->v34);
            r->w0 = in->nA;
            r->w4 = in->nB;
            n = 0;
            for (i = 0; i < r->w4; i++) {
                e = &r->pC[i];
                for (j = 0;; j++) {
                    if (j >= D_0021B0A0[0] || e->u.key < D_0021B0A4[0][j].key) {
                        if (n < 0x100) {
                            for (k = 0;; k++) {
                                if (k >= n) {
                                    missing[n] = e->u.key;
                                    n++;
                                    break;
                                }
                                if (e->u.key == missing[k])
                                    break;
                            }
                        }
                        e->u.s.b = 0;
                        e->u.s.a = 0;
                        goto next;
                    }
                    if (e->u.key == D_0021B0A4[0][j].key) {
                        e->u.s.b = j;
                        e->u.s.a = D_0021B0A4[0][j].val;
                        goto next;
                    }
                }
            next:;
            }
            ok = 1;
        }
    done:
        if (!ok) {
            func_113CD8((char *)r);
            return 0;
        }
    }
    return r;
}
