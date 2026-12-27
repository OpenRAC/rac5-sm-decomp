/* RAC5 role
 * Symbol: func_1D8120
 * Name: InitTimedTableState
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Installs the shared table, selects state two on the linked record and sets
 *   the owner timer to 750. Returns one.
 * Evidence: The table and state share a record while the timer belongs to the owner.
 *   The table contents are unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1D95B0
 */
typedef struct Rec { char *tab; int st; } Rec;
typedef struct Obj { char pad00[0x58]; Rec *f58; char pad5C[0x14]; float f70; } Obj;
extern char D_00243B90[];
int func_1D8120(Obj *o)
{
    Rec *r = o->f58;
    r->tab = D_00243B90;
    r->st = 2;
    o->f70 = 750.0f;
    return 1;
}
