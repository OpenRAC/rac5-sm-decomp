/* RAC5 role
 * Symbol: func_107A18
 * Name: PrepareModelHeader
 * Kind: inferred
 * Subsystem: Model / Asset setup
 * Confidence: medium
 * Behavior: On first use of an object it books the asset size, checks that
 *   the embedded header version is 15.0, and adds the header address to every
 *   nonzero offset in the entries and their item tables so that they become
 *   pointers, then stores and returns the header. When the object is already
 *   set up it clears bit 31 in each sub-record of every entry and returns the
 *   stored header. It returns 0 for a null object or a wrong version.
 * Evidence: func_0EEA80 is the asset-usage counter and receives type 7 with
 *   the size field of the object. The names of the entry and item records and
 *   the meaning of the cleared bit are unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x107A18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x107A18 */
typedef struct {
    int f0;
    float f4;
    unsigned char count;
} Hdr;

typedef struct {
    char pad0[8];
    int f8;
    int p[6];
    char pad1[0x2F - 0x24];
    unsigned char cnt[6];
    unsigned char nsub;
    char pad2[0x40 - 0x36];
} Mesh;

typedef struct {
    char pad0[0x10];
    unsigned f10;
    char pad1[0x20 - 0x14];
} Sub;

typedef struct {
    char pad0[0x68];
    int f68;
    char pad1[0x7C - 0x6C];
    Hdr *f7C;
    char pad2[0xC0 - 0x80];
    Hdr hdr;
} Obj;

typedef struct {
    char pad[0xC];
    int f0C;
} Item;

extern void func_0EEA80(int a, int b);

Hdr *func_107A18(Obj *o)
{
    Hdr *h;
    Mesh *m;
    Mesh *end;
    Sub *q;
    Sub *qe;
    Mesh *t;
    unsigned i;
    unsigned j;
    unsigned k;
    Item *it;

    if (o == 0) {
        return 0;
    }
    h = &o->hdr;
    if (o->f7C != 0) {
        m = (Mesh *)o->hdr.f0;
        end = m + h->count;
        for (; m < end; m++) {
            if (m->f8 != 0) {
                q = (Sub *)m->f8;
                qe = q + m->nsub;
                for (; q < qe; q++) {
                    q->f10 &= 0x7FFFFFFF;
                }
            }
        }
        return o->f7C;
    }
    func_0EEA80(7, o->f68);
    if (h == 0) {
        return 0;
    }
    if (h->f4 != 15.0f) {
        return 0;
    }
    h->f0 += (int)h;
    for (i = 0; i < h->count; i++) {
        t = (Mesh *)h->f0 + i;
        for (j = 0; j < 6; j++) {
            if (t->p[j] != 0) {
                t->p[j] += (int)h;
                for (k = 0; k < t->cnt[j]; k++) {
                    it = (Item *)t->p[j];
                    it += k;
                    it->f0C += (int)h;
                }
            }
        }
        if (t->f8 != 0) {
            t->f8 += (int)h;
        }
    }
    o->f7C = h;
    return h;
}
