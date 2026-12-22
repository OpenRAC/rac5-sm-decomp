/* RAC5 role
 * Symbol: func_189A58
 * Name: ActivateBoltCrankerNodes
 * Kind: descriptive
 * Subsystem: Level objects / Bolt cranker
 * Confidence: medium
 * Behavior: Turns the stored offsets of the object's record (one leading
 *   node and ten more) into addresses by adding the base in D_0021F414,
 *   clearing any node without a class pointer. Returns 0 as soon as one node
 *   cannot be resolved. Depending on a stored progress value it either
 *   advances each node's timer by 10 and runs its class hook, or sets two flag
 *   bits; it then hands the leading node to func_155020 and returns 0, or
 *   resets the record and returns 1.
 * Evidence: The body is the activate slot of the Lvl3BoltCranker class. The
 *   progress test uses func_0272E8 with offset 0x2D and mask 1, and the
 *   finished case calls func_155020 on the leading node. The meaning of the
 *   two flag bits and of the node timer is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x189A58; one complete USA placement
 */

/* LEVEL_03.REL:0x189A58 */
struct Node;

typedef struct Hook {
    char pad_00[0x28];
    void (*run)(struct Node *n);
} Hook;

typedef struct Cls {
    char pad_00[0x10];
    Hook *hook;
} Cls;

typedef struct Node {
    char pad_00[0x34];
    float timer;
    char pad_38[8];
    Cls *cls;
    char pad_44[0x20];
    unsigned int flags;
} Node;

typedef struct Rec {
    int w0;
    float f4;
    Node *first;
    int pad_0C;
    Node *nodes[10];
} Rec;

typedef struct Obj {
    char pad_00[0x46];
    unsigned char b46;
    char pad_47[0xD];
    Rec *rec;
} Obj;

extern int D_0021F414;
extern int func_0272E8(int offset, unsigned char mask);
extern void func_155020(Node *a, int mode);

static __inline__ int Resolve(Node **slot)
{
    Node *t;

    if (*slot == 0) {
        return 0;
    }
    t = (Node *)(D_0021F414 + (int)*slot);
    if (t->cls == 0) {
        *slot = 0;
        return 0;
    }
    *slot = t;
    return 1;
}

int func_189A58(Obj *o)
{
    Rec *r;
    int flag;
    unsigned int i;

    r = o->rec;
    if (!Resolve(&r->first)) {
        return 0;
    }
    flag = func_0272E8(0x2D, 1) != 0;
    for (i = 0; i < 10; i++) {
        if (!Resolve(&r->nodes[i])) {
            return 0;
        }
        if (flag) {
            r->nodes[i]->timer += 10.0f;
            if (r->nodes[i]->cls->hook->run != 0) {
                r->nodes[i]->cls->hook->run(r->nodes[i]);
            }
        } else {
            r->nodes[i]->flags |= 0x20;
            r->nodes[i]->flags |= 0x10;
        }
    }
    if (flag) {
        func_155020(r->first, 1);
        return 0;
    }
    r->w0 = 0;
    r->f4 = 0.033333335f;
    o->b46 = 0;
    return 1;
}
