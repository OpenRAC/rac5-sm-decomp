/* RAC5 role
 * Symbol: func_0C05B8
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0027AA20 and stops if there is none, if its key equals D_001B1350 or
 *   if func_022110 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0F0060 and
 *   the record, or a pair from the record itself, and records in D_001B246C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0027AB20.
 * Evidence: func_0C0520 looks the two keys up in a table and sets
 *   D_0027AB20, func_0BEB98 and func_0BEBD8 test words of the element, and
 *   func_0C7AF0 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C05B8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C05B8 */
extern int D_001B2464;
extern int D_001B2468;
extern char D_001B246C;
extern int D_001B1350;
extern int D_0027AB20;
extern char D_0027AA20[];
extern char D_001C9328[];

extern char *func_0C7AF0(char *a0);
extern char *func_022110(int a0, int a1);
extern int func_0BEB98(char *a0);
extern int func_0BEBD8(char *a0);
extern int func_0F0060(char *a0);
extern int func_0C0520(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0C0520(kind, value) != 0;
}

void func_0C05B8(void)
{
    char *obj;
    char *rec;

    D_001B2464 = 0;
    D_001B2468 = 0;
    obj = func_0C7AF0(D_0027AA20);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001B1350) {
        return;
    }
    rec = func_022110(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0BEB98(obj) != 0) {
        D_001B246C = 1;
        if (func_0BEBD8(obj) != 0) {
            D_001B2464 = 0x0B3B7040;
            D_001B2468 = 0x13AF245F;
        } else {
            D_001B2464 = func_0F0060(D_001C9328);
            D_001B2468 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001B2464 = *(int *)(rec + 0x48);
            D_001B2468 = *(int *)(rec + 0x4C);
        } else {
            D_001B2464 = *(int *)rec;
            D_001B2468 = *(int *)(rec + 4);
        }
        D_001B246C = 0;
    }
    if (!IsPairValid(D_001B2464, D_001B2468)) {
        D_0027AB20 = 0;
    }
}
