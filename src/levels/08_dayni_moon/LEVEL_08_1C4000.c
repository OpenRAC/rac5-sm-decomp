/* RAC5 role
 * Symbol: func_1C4000
 * Name: ActivateMootator
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: medium
 * Behavior: Copies the variant byte of the weapon data into the object and
 *   puts the weapon into its idle state with func_1C4568, passing the current
 *   state and 0.
 * Evidence: func_1C4568 clears the charge, the target and the markers of the
 *   Mootator. That this is the activation step is inferred from the restored
 *   variant byte; the callback table entry was not checked.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C4000; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1C4000 */
typedef struct {
    char pad00[0x4E];
    unsigned char b4E;
} Rec;

typedef struct {
    char pad00[0x44];
    unsigned char b44;
    unsigned char state;
    char pad46[0x12];
    Rec *rec;
} Obj;

extern void func_1C4568(Obj *, int, int);

void func_1C4000(Obj *o)
{
    o->b44 = o->rec->b4E;
    func_1C4568(o, o->state, 0);
}
