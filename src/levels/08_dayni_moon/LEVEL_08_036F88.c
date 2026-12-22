/* RAC5 role
 * Symbol: func_036F88
 * Name: CheckLinkedPairState
 * Kind: inferred
 * Subsystem: Actors / Linked pair
 * Confidence: medium
 * Behavior: Compares the state bytes of the two objects held by a link. Both
 *   in state 7 returns 1. Both in state 3 or both in state 2 run the pair
 *   alignment and return 2. State 5 on one side asks the controller whether to
 *   go on. A controller with a stop flag, or one that answers no, clears the
 *   link, puts both objects in state 4 and returns 0. All other pairs return
 *   2.
 * Evidence: func_037160 moves both objects by one common correction,
 *   func_037E00 and func_037E08 are empty in this build, and the controller is
 *   called through the first entry of its method table. The names of the
 *   states are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x036F88; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x036F88 */
struct Obj;
struct Peer;

struct Pair {
    int a;
    int b;
};

struct Node {
    char pad_00[0x45];
    unsigned char b_45;
};

struct VT {
    int (*fn_00)(struct Peer *p, struct Obj *o);
};

struct Dev {
    struct VT *vt;
};

struct Peer {
    char pad_00[0x58];
    struct Dev *p_58;
    char pad_5C[8];
    unsigned int flags_64;
};

struct St {
    struct Peer *p_00;
    struct Node *p_04;
    struct Node *p_08;
    char pad_0C[0xA2];
    unsigned char b_AE;
};

struct Obj {
    char pad_00[0x58];
    struct St *p_58;
};

extern void func_0368F0(struct Obj *o);
extern void func_037E00(void);
extern void func_037160(struct Obj *o);
extern void func_037E08(void);

static __inline__ void Reset(struct St *st)
{
    st->p_00 = 0;
    st->p_04->b_45 = 4;
    st->p_08->b_45 = 4;
}

int func_036F88(struct Obj *o)
{
    struct St *st;
    struct Pair p;

    st = o->p_58;
    func_0368F0(o);
    if ((st->p_00->flags_64 & 0xE) != 0) {
        Reset(st);
        return 0;
    }
    p = (struct Pair){ st->p_04->b_45, st->p_08->b_45 };
    if (p.a == 3 && p.b == 3) {
        ((void (*)(struct Obj *o))func_037E00)(o);
        func_037160(o);
        o->p_58->b_AE = 1;
    } else if (p.a == 2 && p.b == 2) {
        ((void (*)(struct Obj *o))func_037E00)(o);
        func_037160(o);
    } else if (p.a == 7 && p.b == 7) {
        ((void (*)(struct Obj *o))func_037E08)(o);
        return 1;
    } else if (((p.a == 5 || p.a == 3) && p.b == 5) || (p.a == 5 && p.b == 3)) {
        ((void (*)(struct Obj *o))func_037E08)(o);
        if (st->p_00->p_58->vt->fn_00(st->p_00, o) == 0) {
            Reset(st);
            return 0;
        }
    }
    return 2;
}
