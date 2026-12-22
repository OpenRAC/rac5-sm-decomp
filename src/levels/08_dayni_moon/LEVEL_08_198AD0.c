/* RAC5 role
 * Symbol: func_198AD0
 * Name: ActivateGroundedActor
 * Kind: inferred
 * Subsystem: Actors / Activation
 * Confidence: medium
 * Behavior: Sets flag 0x1000 of an actor and returns 1 at once in state 1.
 *   Otherwise prepares its placement record with func_030140 and snaps the
 *   actor to the ground within one unit with func_014850; returns 0 when
 *   either fails. Then fills a missing default value of the record, finishes
 *   the setup with func_19A1F0, sets a packed state field and returns 1.
 * Evidence: The class table names this function HappyRam::activate.
 *   func_014850 probes the ground below the position at 0x30 and stores the
 *   new height. The word at 0x38 of the record gets the word at 0x10 when it
 *   is 0.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x198AD0; one complete USA placement
 */

/* LEVEL_08.REL:0x198AD0 */
typedef struct {
    char pad_00[0x10];
    int w10;
    char pad_14[0x24];
    int w38;
} Rec;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x0E];
    Rec *rec;
    char pad_58[0x0C];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int packed;
} Obj;

extern int func_030140(Rec *object, Obj *owner);
extern int func_014850(float, char *, char *, int);
extern void func_19A1F0(Obj *o);

int func_198AD0(Obj *o)
{
    Rec *rec;

    o->flags |= 0x1000;
    if (o->state == 1) {
        return 1;
    }
    rec = o->rec;
    if (func_030140(rec, o) != 1) {
        return 0;
    }
    if (func_014850(1.0f, (char *)o + 0x30, 0, 1) == 0) {
        return 0;
    }
    if (rec->w38 == 0) {
        rec->w38 = rec->w10;
    }
    func_19A1F0(o);
    o->packed = (o->packed & 0xFFF0FFFF) | 0x20000;
    return 1;
}
