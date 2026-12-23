/* RAC5 role
 * Symbol: func_18F7F0
 * Name: Skyboard::activate
 * Kind: recovered
 * Subsystem: Skyboard / Board
 * Confidence: high
 * Behavior: Activates the skyboard. It makes the object the current board,
 *   sets its state to 1, installs the handler that emits the nozzle particles
 *   and clears the first three bytes of its record. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Skyboard. func_056DA0 stores the object in a global,
 *   func_18FBB8 stores the new state, and func_190280 emits particles at the
 *   two nozzles in turn.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x18F7F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x18F7F0 */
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

extern void func_056DA0(Obj *o);
extern void func_18FBB8(Obj *o, int state, int mode);
extern void func_190280(Obj *o);

int func_18F7F0(Obj *o)
{
    Rec *r;

    func_056DA0(o);
    func_18FBB8(o, o->state, 1);
    r = o->rec;
    o->owner->handler = (void *)func_190280;
    r->b1 = 0;
    r->b0 = 0;
    r->b2 = 0;
    return 1;
}
