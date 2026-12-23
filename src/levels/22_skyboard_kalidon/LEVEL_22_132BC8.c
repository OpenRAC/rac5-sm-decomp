/* RAC5 role
 * Symbol: func_132BC8
 * Name: Skyboard::activate
 * Kind: recovered
 * Subsystem: Skyboard / Board
 * Confidence: high
 * Behavior: Activates the skyboard. It makes the object the current board,
 *   sets its state to 1, installs the handler that emits the nozzle particles
 *   and clears the first three bytes of its record. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Skyboard. func_053270 stores the object in a global,
 *   func_132F90 stores the new state, and func_133658 emits particles at the
 *   two nozzles in turn.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x132BC8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x132BC8 */
typedef struct {
    char pad0[0xDC];
    void *handler;
} Owner;

typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
} Rec;

typedef struct {
    char pad0[0x45];
    unsigned char state;
    char pad46[2];
    Owner *owner;
    char pad4C[8];
    Rec *rec;
} Obj;

extern void func_053270(Obj *o);
extern void func_132F90(Obj *o, int state, int mode);
extern void func_133658(Obj *o);

int func_132BC8(Obj *o)
{
    Rec *r;

    func_053270(o);
    func_132F90(o, o->state, 1);
    r = o->rec;
    o->owner->handler = (void *)func_133658;
    r->b1 = 0;
    r->b0 = 0;
    r->b2 = 0;
    return 1;
}
