/* RAC5 role
 * Symbol: func_173D08
 * Name: RestartEffectInState
 * Kind: descriptive
 * Subsystem: Effects / State change
 * Confidence: medium
 * Behavior: Releases the object's collision entry through func_171BB0,
 *   stores the new state byte, clears one bit of the flags word and starts the
 *   object again with func_1718F8.
 * Evidence: func_171BB0 removes the entry from the pool and func_1718F8
 *   fills the record again. func_1718F8 also passes this function as the state
 *   callback to another helper. The meaning of the cleared bit is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x173D08; one complete USA placement
 */

/* LEVEL_07.REL:0x173D08 */
typedef struct Obj {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x64 - 0x46];
    int flags;
} Obj;

extern void func_171BB0(Obj *o);
extern int func_1718F8(Obj *o);

void func_173D08(Obj *o, unsigned char state)
{
    func_171BB0(o);
    o->state = state;
    o->flags &= ~8;
    func_1718F8(o);
}
