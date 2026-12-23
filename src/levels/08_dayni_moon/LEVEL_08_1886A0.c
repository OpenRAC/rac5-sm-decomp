/* RAC5 role
 * Symbol: func_1886A0
 * Name: SetArrivalEffectState
 * Kind: descriptive
 * Subsystem: Moby / Navigation
 * Confidence: medium
 * Behavior: Callback of a navigation request. It passes the received state
 *   value on to the timed record at offset 0x58 of the object's state data.
 * Evidence: func_20F378 stores the state in the record, keeps a global
 *   counter of records in state 0 and rolls a new timer. The function has the
 *   shape of the other arrival callbacks that differ only in the offset of the
 *   record. What the record represents is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1886A0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1886A0 */
struct Ent;

typedef struct {
    char pad00[0x58];
    char effect[0x30];
} Owner;

typedef struct {
    char pad00[0x58];
    Owner *owner;
} Object;

extern void func_20F378(struct Ent *effect, int state);

void func_1886A0(Object *object, int state)
{
    func_20F378((struct Ent *)object->owner->effect, state);
}
