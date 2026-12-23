/* RAC5 role
 * Symbol: func_01EEF8
 * Name: CollectSweepHits
 * Kind: descriptive
 * Subsystem: Collision / Probe queries
 * Confidence: high
 * Behavior: Sweeps a point against every object registered in the two pools
 *   at D_001DE3F8 and stores one result record per object that is hit, up to a
 *   given count. Each record receives the contact data from the test plus the
 *   kind and the address of the object. Returns the number of records written.
 * Evidence: func_086A90 fills the candidate list D_001DE4C8 for each pool,
 *   then func_0F6FC8 (mesh with the object frame) or func_01E038 (primitive
 *   shape list) tests each candidate with the same distance limit. The meaning
 *   of the two integer filter arguments is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x01EEF8; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x01EEF8 */
extern "C" {
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Hook {
    unsigned char kind;
    char pad01[3];
    int arg;
} Hook;

typedef struct Ent {
    char pad00[0xC];
    Hook *hook;
    int pad10;
    int test;
} Ent;

typedef struct Cls {
    char pad00[4];
    Ent *ents;
    int test;
} Cls;

typedef struct Obj {
    char pad00[0x40];
    Cls *cls;
    unsigned char idx;
} Obj;

typedef struct Node {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Obj *obj;
} Node;

typedef struct Res {
    char pad00[0xC];
    short h0C;
    short h0E;
    Obj *obj;
    int kind;
} Res;

extern char D_001DE3F8[];
extern Node **D_001DE4C8;

extern int func_086A90(float dy, Node **list, char *rec, int a, int b, int c, int d);
extern int func_0F6FC8(float *dy, Res *res, short *at, int a, int b, int test, Obj *o, int e, float limit);
extern int func_01E038(float *dy, Res *res, int a, int b, int arg, int kind, Obj *o, float limit);

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline Obj *Probe(Node *n, int *test, Hook **hook)
{
    Obj *o;
    Obj *t;
    Ent *ent;

    switch (n->kind) {
    case 2:
        t = n->obj;
        ent = (Ent *)((char *)t->cls->ents + t->idx * 0x34);
        *test = ent->test;
        *hook = ent->hook;
        o = t;
        break;
    case 3:
        o = n->obj;
        *test = o->cls->test;
        *hook = 0;
        break;
    case 4:
        o = n->obj;
        *test = o->cls->test;
        *hook = 0;
        break;
    default:
        *test = 0;
        *hook = 0;
        break;
    }
    return o;
}

int func_01EEF8(float dy, Res *res, int count, int a, int b, int c, int d)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int test;
    Hook *hook;
    char *rec;
    Node **cursor;
    Node **p;
    Node **end;
    Node *n;
    Obj *o;
    Res *item;
    int i;
    int n2;

    i = 0;
    cursor = D_001DE4C8;
    rec = D_001DE3F8;
    do {
        cursor += func_086A90(dy, cursor, rec, a, b, c, d);
        rec += 0x68;
    } while (rec < D_001DE3F8 + 0xD0);
    n2 = cursor - D_001DE4C8;
    p = D_001DE4C8;
    end = p + n2;
    for (; p != end; p++) {
        n = *p;
        o = Probe(n, &test, &hook);
        item = res + i;
        if (test != 0) {
            if (func_0F6FC8(&dy, item, &item->h0C, a, b, test, o, 0, dy) != 0) {
                item->kind = n->kind;
                item->obj = n->obj;
                i++;
                if (i >= count) {
                    return i;
                }
            }
        } else if (hook != 0) {
            if (func_01E038(&dy, item, a, b, hook->arg, hook->kind, o, dy) != 0) {
                item->kind = n->kind;
                item->obj = n->obj;
                item->h0C = 0;
                item->h0E = 0;
                i++;
                if (i >= count) {
                    return i;
                }
            }
        }
    }
    return i;
}
}
