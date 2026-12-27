/* RAC5 role
 * Symbol: func_1FD0A0
 * Name: InitTimedTableState
 * Kind: descriptive
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Installs the shared table, selects state two on the linked record and sets
 *   the owner timer to 750. Returns one.
 * Evidence: The table and state share a record while the timer belongs to the owner.
 *   The table contents are unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1FE5F8
 */
typedef struct Rec { char *tab; int st; } Rec;
typedef struct Obj { char pad00[0x58]; Rec *f58; char pad5C[0x14]; float f70; } Obj;
extern char D_00277E00[];
int func_1FD0A0(Obj *o)
{
    Rec *r = o->f58;
    r->tab = D_00277E00;
    r->st = 2;
    o->f70 = 750.0f;
    return 1;
}
