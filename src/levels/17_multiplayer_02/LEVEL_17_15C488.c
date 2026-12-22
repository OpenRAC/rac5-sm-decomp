/* RAC5 role
 * Symbol: func_15C488
 * Name: LinkCharacterToObject
 * Kind: inferred
 * Subsystem: Multiplayer level 02 / Object interaction
 * Confidence: medium
 * Behavior: Stores a character in an object's node and marks the object as
 *   in use. When the character passes the range test, it resets several fields
 *   of the character, clears bit 49 of its 64-bit flags, rebuilds the object's
 *   slot flags from its table record and writes them to the group table. It
 *   then sets the character's state, spawns an optional effect, selects its
 *   pose and clears bit 10 of the object's flags.
 * Evidence: func_15D1C0 tests that the character is within 4 units;
 *   func_048C50 stores the pose index and func_05D550 and func_05D560 set and
 *   apply an attachment request. The matching release body clears the same
 *   link and sets the same flag bit. The object class and the meaning of the
 *   flags are unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15C488; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15C488 */
typedef struct Ent {
    unsigned char pad0[0xC];
    int c;
    int d;
    int e;
    unsigned char pad18[0x1C];
} Ent;

typedef struct Cfg {
    unsigned char pad0[4];
    Ent *ents;
    unsigned char pad8[0x37];
    unsigned char b3F;
} Cfg;

typedef struct G {
    unsigned char pad0[0x100];
    unsigned short h100;
    unsigned char pad102[6];
    unsigned short h108;
    unsigned short h10A;
    unsigned char pad10C[0x854];
    unsigned long q960;
    unsigned char pad968[0x46C];
    void *pDD4;
} G;

typedef struct Ref {
    unsigned short idx;
    unsigned char pad2;
    unsigned char slot;
} Ref;

typedef struct Node {
    G *g;
    unsigned char pad4[4];
    int w8;
    unsigned char padC[0x24];
    Ref ref;
} Node;

typedef struct Obj {
    unsigned char pad0[0x40];
    Cfg *cfg;
    unsigned char idx;
    unsigned char b45;
    unsigned char pad46[0x12];
    Node *node;
    unsigned char pad5C[8];
    union {
        unsigned int word;
        struct {
            unsigned int low : 3;
            unsigned int bit3 : 1;
            unsigned int mid : 6;
            unsigned int bit10 : 1;
            unsigned int high : 21;
        } bits;
    } flags;
    unsigned char pad68[8];
    int w70;
} Obj;

typedef struct Slot {
    unsigned char pad[0x64];
    unsigned char *tab;
} Slot;

typedef struct Hook {
    unsigned char pad0[0x14];
    float a;
    float b;
    float c;
    float d;
} Hook;

extern Slot D_001CF6F8[];
extern char D_001C82C0[];
extern Hook *D_001B1568;
extern int func_15D1C0(Obj *o, G *g);
extern void func_037618(G *g);
extern void func_079DA0(unsigned int value);
extern void func_020EF8(G *g, int a);
extern void func_073C48(Obj *o, Hook *h, int a, int b, int c, int d, int e, int f,
                        float g, float h2, float i, float j);
extern int func_048C50(G *g, unsigned int a, float blend, int b, int c, float rate);
extern void func_05D550(G *g, int a, int b, int c);
extern void func_05D560(G *g, int a);

void func_15C488(Obj *o, G *g)
{
    Node *n;
    Ref *r;
    Ent *e;
    unsigned int f;
    unsigned int plain;
    unsigned int v;
    unsigned int u;

    n = o->node;
    n->g = g;
    o->b45 = 1;
    if (func_15D1C0(o, g)) {
        n->w8 = 0;
        o->w70 = 0;
        g->pDD4 = D_001C82C0;
        g->h100 = 0x41;
        g->q960 &= 0xFFFDFFFFFFFFFFFFUL;
        g->h108 = 0;
        g->h10A = 0;
        func_037618(n->g);
        func_079DA0(0x10);
        r = &n->ref;
        e = &o->cfg->ents[o->idx];
        f = o->flags.word & 0x1420;
        plain = f | 1;
        v = f | 0x81;
        if (e->c == 0)
            v = plain;
        if (e->d != 0)
            v |= 0x100;
        if (e->e != 0)
            v |= 0x200;
        if (o->cfg->b3F == 1)
            v |= 0x800;
        if (o->flags.bits.bit3)
            v |= 0x400;
        u = v | 0x1010;
        if (n->ref.idx != 0xFFFF)
            *(unsigned short *)(D_001CF6F8[r->slot].tab + (n->ref.idx << 4) + 8) = u;
        func_020EF8(g, 1);
        if (D_001B1568) {
            func_073C48(o, D_001B1568, 0, 0, 0, 0, 0, 1,
                        D_001B1568->a, D_001B1568->b, D_001B1568->c, D_001B1568->d);
        }
        func_048C50(g, 0, 0.15f, 0, 1, 0.0f);
        func_05D550(g, 0xFFFF, 0xFFFF, 0x34);
        func_05D560(g, 0);
        o->flags.bits.bit10 = 0;
    }
}
