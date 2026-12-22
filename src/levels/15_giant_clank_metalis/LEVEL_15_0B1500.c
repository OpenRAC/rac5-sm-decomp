/* RAC5 role
 * Symbol: func_0B1500
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_002441E0 and stops if there is none, if its key equals D_00158120 or
 *   if func_01E9D8 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0D4B98 and
 *   the record, or a pair from the record itself, and records in D_0015923C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_002442E0.
 * Evidence: func_0B1468 looks the two keys up in a table and sets
 *   D_002442E0, func_0AFAE0 and func_0AFB20 test words of the element, and
 *   func_0B8A38 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B1500; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B1500 */
extern int D_00159234;
extern int D_00159238;
extern char D_0015923C;
extern int D_00158120;
extern int D_002442E0;
extern char D_002441E0[];
extern char D_00168BE8[];

extern char *func_0B8A38(char *a0);
extern char *func_01E9D8(int a0, int a1);
extern int func_0AFAE0(char *a0);
extern int func_0AFB20(char *a0);
extern int func_0D4B98(char *a0);
extern int func_0B1468(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0B1468(kind, value) != 0;
}

void func_0B1500(void)
{
    char *obj;
    char *rec;

    D_00159234 = 0;
    D_00159238 = 0;
    obj = func_0B8A38(D_002441E0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_00158120) {
        return;
    }
    rec = func_01E9D8(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0AFAE0(obj) != 0) {
        D_0015923C = 1;
        if (func_0AFB20(obj) != 0) {
            D_00159234 = 0x0B3B7040;
            D_00159238 = 0x13AF245F;
        } else {
            D_00159234 = func_0D4B98(D_00168BE8);
            D_00159238 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_00159234 = *(int *)(rec + 0x48);
            D_00159238 = *(int *)(rec + 0x4C);
        } else {
            D_00159234 = *(int *)rec;
            D_00159238 = *(int *)(rec + 4);
        }
        D_0015923C = 0;
    }
    if (!IsPairValid(D_00159234, D_00159238)) {
        D_002442E0 = 0;
    }
}
