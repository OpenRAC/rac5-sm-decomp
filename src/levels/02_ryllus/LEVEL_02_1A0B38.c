/* RAC5 role
 * Symbol: func_1A0B38
 * Name: UpdateColumn
 * Kind: descriptive
 * Subsystem: Level objects / Column
 * Confidence: medium
 * Behavior: Runs one step of a column object with three states. In state 0
 *   it reads a value with func_1A0F80, enters state 1 when the value is above
 *   the stored target, or equal to it while the returned flag byte is clear,
 *   and moves the column with func_1A0C18. In state 1 it moves the column to
 *   the target and, once that finishes, enters state 2 and adds 1 to the
 *   counter of the owner record.
 * Evidence: The body is the update callback of Level02Column. Equality is
 *   tested within 0.00001, and a nonzero result of func_1A0C18 ends state 1.
 *   What func_1A0F80 measures is described by its own source as a count of
 *   accepted targets.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A0B38; one complete USA placement
 */

/* LEVEL_02.REL:0x1A0B38 */
extern float fabsf(float x);

typedef struct {
    char pad00[0x70];
    float count;
} Owner;

typedef struct {
    Owner *owner;
    float target;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Rec *rec;
} Obj;

extern float func_1A0F80(Obj *o, unsigned char *out);
extern int func_1A0C18(Obj *o, float f);

static __inline__ unsigned char Near(float a, float b)
{
    if (!(fabsf(a - b) <= 9.999999747378752e-06f))
        return 0;
    return 1;
}

static __inline__ void SetState(Obj *o, int state)
{
    o->state = state;
}

void func_1A0B38(Obj *o)
{
    unsigned char out[16];
    Rec *r = o->rec;
    float f;

    if (o->state == 0) {
        f = func_1A0F80(o, out);
        if (r->target < f || (Near(r->target, f) && out[0] == 0))
            SetState(o, 1);
        func_1A0C18(o, f);
    } else if (o->state == 1) {
        if (func_1A0C18(o, r->target) != 0) {
            SetState(o, 2);
            r->owner->count = r->owner->count + 1.0f;
        }
    }
}
