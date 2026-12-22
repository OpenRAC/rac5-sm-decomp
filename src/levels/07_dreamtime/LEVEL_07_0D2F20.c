/* RAC5 role
 * Symbol: func_0D2F20
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_003422A0 and stops if there is none, if its key equals D_002177A0 or
 *   if func_024C38 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_112498 and
 *   the record, or a pair from the record itself, and records in D_002188BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_003423A0.
 * Evidence: func_0D2E88 looks the two keys up in a table and sets
 *   D_003423A0, func_0D1500 and func_0D1540 test words of the element, and
 *   func_0DA458 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D2F20; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D2F20 */
extern int D_002188B4;
extern int D_002188B8;
extern char D_002188BC;
extern int D_002177A0;
extern int D_003423A0;
extern char D_003422A0[];
extern char D_00229168[];

extern char *func_0DA458(char *a0);
extern char *func_024C38(int a0, int a1);
extern int func_0D1500(char *a0);
extern int func_0D1540(char *a0);
extern int func_112498(char *a0);
extern int func_0D2E88(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D2E88(kind, value) != 0;
}

void func_0D2F20(void)
{
    char *obj;
    char *rec;

    D_002188B4 = 0;
    D_002188B8 = 0;
    obj = func_0DA458(D_003422A0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_002177A0) {
        return;
    }
    rec = func_024C38(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0D1500(obj) != 0) {
        D_002188BC = 1;
        if (func_0D1540(obj) != 0) {
            D_002188B4 = 0x0B3B7040;
            D_002188B8 = 0x13AF245F;
        } else {
            D_002188B4 = func_112498(D_00229168);
            D_002188B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_002188B4 = *(int *)(rec + 0x48);
            D_002188B8 = *(int *)(rec + 0x4C);
        } else {
            D_002188B4 = *(int *)rec;
            D_002188B8 = *(int *)(rec + 4);
        }
        D_002188BC = 0;
    }
    if (!IsPairValid(D_002188B4, D_002188B8)) {
        D_003423A0 = 0;
    }
}
