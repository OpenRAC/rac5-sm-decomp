/* RAC5 role
 * Symbol: func_0AAAE8
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0019E260 and stops if there is none, if its key equals D_00113A30 or
 *   if func_01EE10 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0CA280 and
 *   the record, or a pair from the record itself, and records in D_00114B4C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0019E360.
 * Evidence: func_0AAA50 looks the two keys up in a table and sets
 *   D_0019E360, func_0A90C8 and func_0A9108 test words of the element, and
 *   func_0B2020 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AAAE8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AAAE8 */
extern int D_00114B44;
extern int D_00114B48;
extern char D_00114B4C;
extern int D_00113A30;
extern int D_0019E360;
extern char D_0019E260[];
extern char D_0012A3A8[];

extern char *func_0B2020(char *a0);
extern char *func_01EE10(int a0, int a1);
extern int func_0A90C8(char *a0);
extern int func_0A9108(char *a0);
extern int func_0CA280(char *a0);
extern int func_0AAA50(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0AAA50(kind, value) != 0;
}

void func_0AAAE8(void)
{
    char *obj;
    char *rec;

    D_00114B44 = 0;
    D_00114B48 = 0;
    obj = func_0B2020(D_0019E260);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_00113A30) {
        return;
    }
    rec = func_01EE10(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0A90C8(obj) != 0) {
        D_00114B4C = 1;
        if (func_0A9108(obj) != 0) {
            D_00114B44 = 0x0B3B7040;
            D_00114B48 = 0x13AF245F;
        } else {
            D_00114B44 = func_0CA280(D_0012A3A8);
            D_00114B48 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_00114B44 = *(int *)(rec + 0x48);
            D_00114B48 = *(int *)(rec + 0x4C);
        } else {
            D_00114B44 = *(int *)rec;
            D_00114B48 = *(int *)(rec + 4);
        }
        D_00114B4C = 0;
    }
    if (!IsPairValid(D_00114B44, D_00114B48)) {
        D_0019E360 = 0;
    }
}
