/* RAC5 role
 * Symbol: func_020540
 * Name: ProbeDownIgnoringObject
 * Kind: descriptive
 * Subsystem: Collision / Probe queries
 * Confidence: high
 * Behavior: Tests a vertical probe of a given length above a point against
 *   the ground grid and against every object registered in the two pools at
 *   D_0024A578, except one object given by the caller when it is registered as
 *   kind 2. Each hit shortens the probe and records the kind and the object in
 *   the result. Returns 1 when something was hit and then writes the remaining
 *   distance through the first argument.
 * Evidence: func_1122F0 receives the grid D_0021F41C, func_0956D0 fills the
 *   list D_0024A648 with the candidates, and func_112E90 (mesh) or func_01FA98
 *   (primitive shapes) is called for each one. The names of the object kinds
 *   2, 3 and 4 are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x020540; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x020540 */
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

extern char D_0024A578[];
extern Node **D_0024A648;
extern int D_0021F41C;

extern int func_1122F0(float *dy, Res *res, short *at, Vec3 *q, int g);
extern int func_0956D0(Node **list, char *rec, Vec4 *pos, Vec3 *q, int a, int b);
extern int func_112E90(float *dy, Res *res, short *at, Vec3 *q, int test, Obj *o);
extern int func_01FA98(float *dy, Res *res, Vec3 *q, int arg, int kind, Obj *o);

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline void Lower(Vec4 *p, Vec3 *q, float drop)
{
    p->x = q->x;
    p->y = q->y - drop;
    p->z = q->z;
}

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

int func_020540(float dy, float *out, Res *res, Vec3 *q, int a, int b, Obj *skip)
{
    Vec4 pos[1];
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Vec4 *pp;
    int test;
    Hook *hook;
    char *rec;
    Node **cursor;
    Node **p;
    Node **end;
    Node *n;
    Obj *o;
    int hit;
    int n2;

    hit = 0;
    if (func_1122F0(&dy, res, &res->h0C, q, D_0021F41C) != 0) {
        hit = 1;
        res->kind = hit;
    }
    Lower(pos, q, dy);
    pp = pos;
    cursor = D_0024A648;
    rec = D_0024A578;
    do {
        cursor += func_0956D0(cursor, rec, pp, q, a, b);
        rec += 0x68;
    } while (rec < D_0024A578 + 0xD0);
    n2 = cursor - D_0024A648;
    p = D_0024A648;
    end = p + n2;
    for (; p != end; p++) {
        n = *p;
        if (n->kind == 2 && n->obj == skip) {
            continue;
        }
        o = Probe(n, &test, &hook);
        if (test != 0) {
            if (func_112E90(&dy, res, &res->h0C, q, test, o) != 0) {
                hit = 1;
                res->kind = n->kind;
                res->obj = n->obj;
            }
        } else if (hook != 0) {
            if (func_01FA98(&dy, res, q, hook->arg, hook->kind, o) != 0) {
                hit = 1;
                res->kind = n->kind;
                res->obj = n->obj;
                res->h0C = 0;
                res->h0E = 0;
            }
        }
    }
    if (hit) {
        *out = dy;
    }
    return hit;
}
}
