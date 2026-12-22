/* RAC5 role
 * Symbol: func_0D7850
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00343EA0 and stops if there is none, if its key equals D_00218460 or
 *   if func_024FD0 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_115790 and
 *   the record, or a pair from the record itself, and records in D_0021957C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00343FA0.
 * Evidence: func_0D77B8 looks the two keys up in a table and sets
 *   D_00343FA0, func_0D5E30 and func_0D5E70 test words of the element, and
 *   func_0DED88 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D7850; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D7850 */
extern int D_00219574;
extern int D_00219578;
extern char D_0021957C;
extern int D_00218460;
extern int D_00343FA0;
extern char D_00343EA0[];
extern char D_002293E8[];

extern char *func_0DED88(char *a0);
extern char *func_024FD0(int a0, int a1);
extern int func_0D5E30(char *a0);
extern int func_0D5E70(char *a0);
extern int func_115790(char *a0);
extern int func_0D77B8(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D77B8(kind, value) != 0;
}

void func_0D7850(void)
{
    char *obj;
    char *rec;

    D_00219574 = 0;
    D_00219578 = 0;
    obj = func_0DED88(D_00343EA0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_00218460) {
        return;
    }
    rec = func_024FD0(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0D5E30(obj) != 0) {
        D_0021957C = 1;
        if (func_0D5E70(obj) != 0) {
            D_00219574 = 0x0B3B7040;
            D_00219578 = 0x13AF245F;
        } else {
            D_00219574 = func_115790(D_002293E8);
            D_00219578 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_00219574 = *(int *)(rec + 0x48);
            D_00219578 = *(int *)(rec + 0x4C);
        } else {
            D_00219574 = *(int *)rec;
            D_00219578 = *(int *)(rec + 4);
        }
        D_0021957C = 0;
    }
    if (!IsPairValid(D_00219574, D_00219578)) {
        D_00343FA0 = 0;
    }
}
