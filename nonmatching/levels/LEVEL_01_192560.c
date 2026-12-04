/* USA LEVEL_01.REL:0x192560, 216-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0. Linked 216 bytes,
 * 10 differing words, first at +0x18. No matching credit.
 * The handler receives the owner as the last argument.
 * Reopen with a source form that preserves the node, previous link and next link lifetimes while retaining the observed callback arguments.
 */

/* LEVEL_01:0x192560 -- when the record is linked, unlinks its node; otherwise, if the object is idle and its target has a handler in its class, calls it with the global scale (halved in mode 2). */
typedef struct Target Target;
typedef struct Obj Obj;

typedef struct Class {
    char pad_00[0x20];
    int (*fn)(Target *target, int element, int hit_class, const float *source,
              float scale, const float *direction, Obj *owner);
} Class;

struct Target {
    char pad_00[0x40];
    Class *cls;
};

typedef struct Node {
    struct Node *next;
    char pad04[0x10];
    struct Node *prev;
} Node;

typedef struct Rec {
    int w00;
    Node node;
    char pad1C[0x24 - 0x1C];
    int w24;
    Target *target;
} Rec;

struct Obj {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0x12];
    Rec *rec;
};

typedef struct Sub {
    int mode;
    float scale;
    int b;
    int c;
} Sub;

typedef struct Cfg {
    char pad_00[0xFA0];
    Sub sub;
} Cfg;

extern Cfg D_00218D58;

static __inline__ int GetMode(Cfg *c)
{
    return c->sub.mode;
}

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
    }
}

void func_192560(Obj *o)
{
    Rec *r;
    Target *t;
    Class *cls;
    Cfg *c;
    Sub *s;
    float f;
    Node *n;

    r = o->rec;
    n = &r->node;
    if (r->w24 != 0) {
        unlinkNode(n);
        return;
    }
    t = r->target;
    if (t == 0) {
        return;
    }
    if (o->b45 != 0) {
        return;
    }
    cls = t->cls;
    if (cls->fn == 0) {
        return;
    }
    c = &D_00218D58;
    s = &c->sub;
    if (GetMode(c) >= 0 && GetMode(c) >= 2 && GetMode(c) == 2) {
        f = s->scale * 0.5f;
    } else {
        f = s->scale;
    }
    cls->fn(t, s->b, s->c, 0, f, 0, o);
}
