/* RAC5 role
 * Symbol: func_0DBE68
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0037BC20 and stops if there is none, if its key equals D_0024C360 or
 *   if func_024EF0 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_11FBE8 and
 *   the record, or a pair from the record itself, and records in D_0024D47C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0037BD20.
 * Evidence: func_0DBDD0 looks the two keys up in a table and sets
 *   D_0037BD20, func_0DA448 and func_0DA488 test words of the element, and
 *   func_0E33C8 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DBE68; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DBE68 */
extern int D_0024D474;
extern int D_0024D478;
extern char D_0024D47C;
extern int D_0024C360;
extern int D_0037BD20;
extern char D_0037BC20[];
extern char D_0025E0E8[];

extern char *func_0E33C8(char *a0);
extern char *func_024EF0(int a0, int a1);
extern int func_0DA448(char *a0);
extern int func_0DA488(char *a0);
extern int func_11FBE8(char *a0);
extern int func_0DBDD0(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0DBDD0(kind, value) != 0;
}

void func_0DBE68(void)
{
    char *obj;
    char *rec;

    D_0024D474 = 0;
    D_0024D478 = 0;
    obj = func_0E33C8(D_0037BC20);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_0024C360) {
        return;
    }
    rec = func_024EF0(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0DA448(obj) != 0) {
        D_0024D47C = 1;
        if (func_0DA488(obj) != 0) {
            D_0024D474 = 0x0B3B7040;
            D_0024D478 = 0x13AF245F;
        } else {
            D_0024D474 = func_11FBE8(D_0025E0E8);
            D_0024D478 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_0024D474 = *(int *)(rec + 0x48);
            D_0024D478 = *(int *)(rec + 0x4C);
        } else {
            D_0024D474 = *(int *)rec;
            D_0024D478 = *(int *)(rec + 4);
        }
        D_0024D47C = 0;
    }
    if (!IsPairValid(D_0024D474, D_0024D478)) {
        D_0037BD20 = 0;
    }
}
