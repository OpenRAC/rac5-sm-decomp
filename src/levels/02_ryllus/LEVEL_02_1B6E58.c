/* RAC5 role
 * Symbol: func_1B6E58
 * Name: UpdateBoundsRegistration
 * Kind: inferred
 * Subsystem: Collision / Object bounds
 * Confidence: medium
 * Behavior: Asks func_1B6650 which state the object should take. For any
 *   answer except 8 it only changes the state, to 9 or 15. For 8 it changes to
 *   state 11 when func_031288 reports a hit, then builds the option bits from
 *   the object's type record and moves its bounding box into the D_00246BF8
 *   table that suits its size.
 * Evidence: func_088610 supplies the box corners, a side longer than 8
 *   selects the second table, and func_09BC40 registers the node with the
 *   option bits. func_1B5FC0 receives the old and the new state byte. The
 *   meaning of the states is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B6E58; one complete USA placement
 */

/* LEVEL_02.REL:0x1B6E58 */
typedef struct { float x, y, z; } Vec3;
typedef struct { char pad00[0x0C]; int w0C; int w10; int w14; char pad18[0x34 - 0x18]; } Rec34;
typedef struct { char pad00[4]; Rec34 *recs; char pad08[0x3F - 8]; unsigned char b3F; } Type;

typedef struct State State;
struct State {
    State *next;
    char pad04[0x0F - 4];
    unsigned char b0F;
    int w10;
    State **prev;
};


typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    unsigned char b45;
    char pad46[0x54 - 0x46];
    void *owner;
    State *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
} Obj;

extern char D_00246BF8[][0x68];
extern char D_0023D908[];

extern int func_1B6650(Obj *o);
extern int func_031288(void *owner, Obj *o, char *tbl, int zero);
extern void func_1B5FC0(Obj *o, int from, int to);
extern int func_088610(Vec3 *lo, Vec3 *hi, int w);
extern void func_09BC40(char *slot, State *st, Vec3 *lo, Vec3 *hi, unsigned int bits);

static __inline__ void Unlink(State *s)
{
    if (s->prev != 0) {
        *s->prev = s->next;
        if (s->next == 0) {
            s->prev = 0;
        } else {
            s->next->prev = s->prev;
            s->prev = 0;
        }
    }
}

static __inline__ unsigned char StateFor(int request)
{
    if (request == 9)
        return 9;
    return 15;
}

static __inline__ void ChangeState(Obj *o, unsigned char to)
{
    func_1B5FC0(o, o->b45, to);
}

void func_1B6E58(Obj *obj)
{
    State *st;
    void *owner;
    int r;
    Type *type;
    Rec34 *rec;
    Vec3 lo;
    Vec3 hi;
    float dx;
    float dz;
    unsigned int tf;
    unsigned int base;
    unsigned int alt;
    unsigned int f;
    unsigned int fl;
    int idx;
    int sel;
    Vec3 *lop;

    r = func_1B6650(obj);
    if (r != 8) {
        ChangeState(obj, StateFor(r));
        return;
    }
    owner = obj->owner;
    if (func_031288(owner, obj, D_0023D908, 0) != 0)
        ChangeState(obj, 0xB);
    tf = obj->flags;
    type = obj->type;
    base = tf & 0x1420;
    rec = type->recs + obj->b44;
    alt = base | 1;
    f = base | 0x81;
    if (rec->w0C == 0)
        f = alt;
    if (rec->w10 != 0)
        f |= 0x100;
    if (rec->w14 != 0)
        f |= 0x200;
    if (type->b3F == 1)
        f |= 0x800;
    if ((tf >> 3) & 1)
        f |= 0x400;
    fl = f | 0x10;
    st = obj->state;
    if (func_088610(&lo, &hi, st->w10) != 0) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (8.0f < dx || 8.0f < dz)
            idx = 1;
        else
            idx = 0;
        lop = &lo;
        sel = idx;
        Unlink(st);
        st->b0F = idx;
        func_09BC40(D_00246BF8[sel], st, lop, &hi, fl);
    } else {
        Unlink(st);
    }
}
