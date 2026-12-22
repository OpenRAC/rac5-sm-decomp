/* RAC5 role
 * Symbol: func_087758
 * Name: RegisterParticleType
 * Kind: inferred
 * Subsystem: Particles / Type table
 * Confidence: medium
 * Behavior: Claims a slot in the 256-entry table of D_001EDE50 for a 16-byte
 *   descriptor and returns its index. When the table is full it returns -1,
 *   unless the flag argument allows it to reuse the last entry that is marked
 *   reusable and has an empty list. It copies the descriptor, stores the width
 *   and height for its texture format and an items-per-4096-bytes count minus
 *   one, resets the entry's list links and marks the table dirty. When the
 *   descriptor's word at 12 is set, the index is also appended to a list.
 * Evidence: func_08A010 is the texture size routine DRAW_GetTextureSize. The
 *   accepted function PAR_ClearGroup uses the same table, which places it in
 *   the particle engine. The names of the descriptor fields are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x087758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x087758 */
typedef struct Link {
    struct Link *next;
    struct Link *prev;
} Link;

typedef struct Desc {
    unsigned char b0;
    unsigned char b1;
    unsigned short h2;
    unsigned char pad4[4];
    unsigned short h8;
    unsigned char pad_a[2];
    int wc;
} Desc;

typedef struct Hdr {
    unsigned char b[16];
} Hdr;

typedef struct Ent {
    unsigned char hdr[10];
    unsigned char flags;
    unsigned char pad_b[5];
    Link l10;
    Link *l18;
    Link *l1c;
    unsigned short idx;
    unsigned char b22;
    unsigned char b23;
    unsigned short h24;
    unsigned short h26;
} Ent;

typedef struct Tab {
    unsigned char pad0[0x3C];
    Ent ents[256];
    int count;
    unsigned char pad2840[0x200];
    unsigned short list[0x100];
    int listn;
    unsigned char pad2C44[5];
    unsigned char dirty;
} Tab;

extern Tab D_001EDE50;

extern void func_08A010(int *w, int *h, int fmt);

static inline int link_self(Link *h)
{
    int t = h->prev == h;

    return t;
}

static inline long long ent_idle(Ent *p)
{
    long long idle = 0;
    Link *h = p->l1c;

    if (h == &p->l10)
        idle = link_self(h);
    return idle;
}

int func_087758(Desc *d, int flag)
{
    int idx = D_001EDE50.count;
    int per = 0x1000 / d->h8;
    Ent *e = &D_001EDE50.ents[idx];
    int w;
    int h;

    if (idx >= 256) {
        Ent *p;
        if (flag) {
            for (p = e - 1;; p--) {
                if (p == D_001EDE50.ents)
                    return -1;
                if ((p->flags & 1) && (ent_idle(p) & 0xFF) != 0)
                    break;
            }
            e = p;
            idx = p - D_001EDE50.ents;
        } else {
            return -1;
        }
    } else {
        D_001EDE50.count = idx + 1;
    }
    func_08A010(&w, &h, d->h2 & 0x7FF);
    *(Hdr *)e = *(Hdr *)d;
    e->h24 = w;
    e->h26 = h;
    e->l18 = &e->l10;
    e->l1c = &e->l10;
    e->idx = idx;
    e->b23 = per - 1;
    e->b22 = 0;
    e->l10.prev = &e->l10;
    e->l10.next = &e->l10;
    D_001EDE50.dirty = 1;
    if (d->wc) {
        D_001EDE50.list[D_001EDE50.listn] = idx;
        D_001EDE50.listn++;
    }
    return idx;
}
