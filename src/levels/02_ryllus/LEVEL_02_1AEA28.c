/* RAC5 role
 * Symbol: func_1AEA28
 * Name: ActivatePlayerChange
 * Kind: descriptive
 * Subsystem: Moby classes / Activation
 * Confidence: medium
 * Behavior: Turns the resource offsets in the record of an object into
 *   addresses by adding the resource base. The first two must point to a
 *   target whose word +0x40 is set and the third must not be 0; otherwise the
 *   function returns 0. The fourth is optional, and the last two are cleared
 *   when their target is not set. Returns 1 on success.
 * Evidence: The class table of PlayerChange names this function as its
 *   activate callback. The base D_0021BD54 and the test of word +0x40 are used
 *   in the same way by other activate callbacks. What the targets are and what
 *   the class changes on the player is not visible here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AEA28; one complete USA placement
 */

/* LEVEL_02.REL:0x1AEA28 */
typedef struct Rec {
    int required_00;
    int required_04;
    int data_08;
    int optional_0C;
    char pad_10[0x10];
    int link_20;
    int link_24;
} Rec;

typedef struct Obj {
    char pad_00[0x54];
    Rec *rec;
} Obj;

extern int D_0021BD54;

static __inline__ int Rebase(int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021BD54 + *slot;
    return 1;
}

static __inline__ int ResolveLink(int *slot)
{
    int target;

    if (*slot == 0)
        return 0;
    target = D_0021BD54 + *slot;
    if (*(int *)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = target;
    return 1;
}

int func_1AEA28(Obj *o)
{
    Rec *rec = o->rec;

    if (!ResolveLink(&rec->required_00))
        return 0;
    if (!ResolveLink(&rec->required_04))
        return 0;
    if (!Rebase(&rec->data_08))
        return 0;
    if (rec->optional_0C != 0)
        rec->optional_0C = D_0021BD54 + rec->optional_0C;
    ResolveLink(&rec->link_20);
    ResolveLink(&rec->link_24);
    return 1;
}
