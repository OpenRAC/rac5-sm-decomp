/* RAC5 role
 * Symbol: func_0BF590
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0027ADA0 and stops if there is none, if its key equals D_001B27D0 or
 *   if func_021758 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0EE898 and
 *   the record, or a pair from the record itself, and records in D_001B38EC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0027AEA0.
 * Evidence: func_0BF4F8 looks the two keys up in a table and sets
 *   D_0027AEA0, func_0BDB70 and func_0BDBB0 test words of the element, and
 *   func_0C6AC8 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BF590; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BF590 */
extern int D_001B38E4;
extern int D_001B38E8;
extern char D_001B38EC;
extern int D_001B27D0;
extern int D_0027AEA0;
extern char D_0027ADA0[];
extern char D_001CA8A8[];

extern char *func_0C6AC8(char *a0);
extern char *func_021758(int a0, int a1);
extern int func_0BDB70(char *a0);
extern int func_0BDBB0(char *a0);
extern int func_0EE898(char *a0);
extern int func_0BF4F8(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0BF4F8(kind, value) != 0;
}

void func_0BF590(void)
{
    char *obj;
    char *rec;

    D_001B38E4 = 0;
    D_001B38E8 = 0;
    obj = func_0C6AC8(D_0027ADA0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001B27D0) {
        return;
    }
    rec = func_021758(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0BDB70(obj) != 0) {
        D_001B38EC = 1;
        if (func_0BDBB0(obj) != 0) {
            D_001B38E4 = 0x0B3B7040;
            D_001B38E8 = 0x13AF245F;
        } else {
            D_001B38E4 = func_0EE898(D_001CA8A8);
            D_001B38E8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001B38E4 = *(int *)(rec + 0x48);
            D_001B38E8 = *(int *)(rec + 0x4C);
        } else {
            D_001B38E4 = *(int *)rec;
            D_001B38E8 = *(int *)(rec + 4);
        }
        D_001B38EC = 0;
    }
    if (!IsPairValid(D_001B38E4, D_001B38E8)) {
        D_0027AEA0 = 0;
    }
}
