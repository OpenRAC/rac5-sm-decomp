/* RAC5 role
 * Symbol: func_10E2E0
 * Name: OnAnimStateChanged
 * Kind: inferred
 * Subsystem: Animation / State sounds
 * Confidence: medium
 * Behavior: Changes an object from one state byte to another and does
 *   nothing when both are equal. Leaving state 1 toggles a direction flag.
 *   Entering state 1 or 2 may start one of two positional sounds, when the
 *   current table entry has a fixed id and the direction tests on the state
 *   values agree. It then clears a counter when the old state was nonzero and
 *   stores the new state.
 * Evidence: func_0733A8 starts a positional sound for an object with four
 *   float ratios taken from the sound record. D_002E7240 and D_002E7244 are
 *   the two sound records. The meaning of the id 0x7808F395 and of the
 *   compared floats is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10E2E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10E2E0 */
typedef struct {
    char pad00[0x20];
    int id;
    char pad24[0x10];
} Ent;

typedef struct {
    char pad00[4];
    Ent *ents;
} Tbl;

typedef struct {
    char pad00[0x18];
    float v[2];
} Rec;

typedef struct {
    char pad00[4];
    float f04;
    char pad08[8];
    float f10;
    char pad14[0x50];
    int i64;
    char pad68;
    unsigned char b69;
    char pad6A;
    unsigned char b6B;
} State;

typedef struct {
    char pad00[0x14];
    float a;
    float b;
    float c;
    float d;
} Fx;

typedef struct {
    char pad00[0x40];
    Tbl *tbl;
    unsigned char idx;
    unsigned char mode;
    char pad46[0xE];
    Rec *rec;
    State *st;
} Obj;

extern Fx *D_002E7240;
extern Fx *D_002E7244;

extern void func_0733A8(Obj *o, Fx *fx, int p0, int p1, int p2, int p3, int p4, int p5, float a, float b, float c, float d);

void func_10E2E0(Obj *o, unsigned char old, unsigned char new)
{
    Rec *rec;
    State *st;
    Fx *fx;
    int up;
    int lt;

    if (old == new) {
        return;
    }
    rec = o->rec;
    st = o->st;
    if (old == 1) {
        st->b6B = (st->b6B == 0);
    }
    switch (new) {
    case 1:
        if (st->b69 == 0) {
            goto done;
        }
        up = st->b6B ? st->f04 < st->f10 : st->f04 > st->f10;
        lt = rec->v[st->b6B] < rec->v[st->b6B ? 0 : 1];
        if (o->tbl->ents[o->idx].id != 0x7808F395 || !up || !lt) {
            goto done;
        }
        fx = D_002E7240;
        break;
    case 2:
        up = st->b6B ? st->f04 < st->f10 : st->f04 > st->f10;
        lt = rec->v[st->b6B] < rec->v[st->b6B ? 0 : 1];
        if (o->tbl->ents[o->idx].id != 0x7808F395 || up || lt) {
            goto done;
        }
        fx = D_002E7244;
        break;
    case 0:
    default:
        o->mode = new;
        return;
    }
    if (fx != 0) {
        func_0733A8(o, fx, 0, 0, 0, 0, 0, 1, fx->a, fx->b, fx->c, fx->d);
    }
done:
    if (old != 0) {
        st->i64 = 0;
    }
    o->mode = new;
}
