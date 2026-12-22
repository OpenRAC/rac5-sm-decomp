/* RAC5 role
 * Symbol: func_087570
 * Name: RegisterParticleType
 * Kind: inferred
 * Subsystem: Particles / Type table
 * Confidence: medium
 * Behavior: Claims a slot in the 256-entry table of D_0024E6D0 for a 16-byte
 *   descriptor and returns its index. When the table is full it returns -1,
 *   unless the flag argument allows it to reuse the last entry that is marked
 *   reusable and has an empty list. It copies the descriptor, stores the width
 *   and height for its texture format and an items-per-4096-bytes count minus
 *   one, resets the entry's list links and marks the table dirty. When the
 *   descriptor's word at 12 is set, the index is also appended to a list.
 * Evidence: func_089ED0 is the texture size routine DRAW_GetTextureSize. The
 *   accepted function PAR_ClearGroup uses the same table, which places it in
 *   the particle engine. The names of the descriptor fields are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x087570; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x087570 */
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

extern Tab D_0024E6D0;

extern void func_089ED0(int *w, int *h, int fmt);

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

int func_087570(Desc *d, int flag)
{
    int idx = D_0024E6D0.count;
    int per = 0x1000 / d->h8;
    Ent *e = &D_0024E6D0.ents[idx];
    int w;
    int h;

    if (idx >= 256) {
        Ent *p;
        if (flag) {
            for (p = e - 1;; p--) {
                if (p == D_0024E6D0.ents)
                    return -1;
                if ((p->flags & 1) && (ent_idle(p) & 0xFF) != 0)
                    break;
            }
            e = p;
            idx = p - D_0024E6D0.ents;
        } else {
            return -1;
        }
    } else {
        D_0024E6D0.count = idx + 1;
    }
    func_089ED0(&w, &h, d->h2 & 0x7FF);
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
    D_0024E6D0.dirty = 1;
    if (d->wc) {
        D_0024E6D0.list[D_0024E6D0.listn] = idx;
        D_0024E6D0.listn++;
    }
    return idx;
}
